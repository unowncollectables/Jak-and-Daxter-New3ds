/* witness_jak.c -- Jak and Daxter New 3DS: THE WITNESS client.
 *
 * Implements phase1/witness-adoption-design.md section 11 step 2,
 * from the reference block (the-witness/client/
 * gfx_ctr_witness_block.inc.cpp) with the Jak fence re-derived:
 * tag from the build stamp, svcGetSystemTick clock, raw
 * svcCreateThread core probe (selection only -- the sampler
 * itself is created with libctru threadCreate since B70: a raw
 * thread has no per-thread reent, and the sampler's first
 * snprintf/fopen svcBreak'd on B69's Azahar gate), GK counters
 * via gklite.h's exported accessors. The design's Phase 3 additions that postdate the B31
 * reference are implemented here from the design text (sec 6):
 * the socket RETRY LADDER with named errnos, stream ON by
 * construction, beacon discovery, and the RECEIVE CENSUS
 * (discrx= counters split by class, per-class receipt lines,
 * adoption / revert lines) from day one.
 *
 * Structure, mirroring the reference:
 *   - a lock-free snapshot CELL in ordinary C-host memory. Engine
 *     and kernel code only stamp it: plain volatile stores + a
 *     sequence bump, no locks, no formatting, no I/O.
 *   - a SAMPLER on its own thread (probed core, sec 4) waking
 *     every 250 ms; it does ALL formatting and ALL I/O through
 *     its own channels: a private FILE* flushed per line
 *     (sdmc:/jak3ds/jak-<build>-witness.log) and a live UDP
 *     stream, tag-first, same sequence numbers on both.
 *   - NOTHING here allocates from the GOAL heaps / statics /
 *     types regions (design 7): the cell is a C static, the
 *     sampler stack and the soc buffer are C-host allocations
 *     taken at witness start, and there is zero per-frame
 *     allocation anywhere in this file.
 */
#include "witness_jak.h"

#if JAK_WITNESS

#include <3ds.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/* SD root (frozen, design 2.5). Host-test builds override. */
#ifndef JAKW_SD_ROOT
  #define JAKW_SD_ROOT "sdmc:/jak3ds"
#endif

#define JAKW_RING        32
#define JAKW_BRK_RING    8
#define JAKW_WITNESS_PORT 39731
#define JAKW_TICKS_PER_MS 268123.480 /* svcGetSystemTick Hz / 1000 */

/* GK live counters (gklite.h exports; declared here per the
 * tree's local-extern house pattern, so this file does not drag
 * the kernel header into the host-test build). */
extern uint32_t gk_switches(void);
extern uint32_t gk_recycles(void);
extern void gk_stats(uint32_t* suspends, uint32_t* throws_,
                     uint32_t* exits);
extern void gk_common_stats(uint32_t* used, uint32_t* free_blocks,
                            uint32_t* largest_free);

/* ---- the one clock (design 2.3) ---------------------------------- */
static u64 jakw_now_ms(void)
{
  const u64 t = svcGetSystemTick();
  return (t * 1000ULL) / 268123480ULL;
}

/* ---- the cell ----------------------------------------------------- */
struct JakWRingEntry {
  volatile uint32_t ulSeq;
  volatile int      iWaypoint;
  volatile u64      tmMs;
  volatile uint32_t iFrames;   /* witness-counted swap returns */
  volatile uint32_t iDraws;    /* witness-counted submits */
};

struct JakWBrkEntry {
  volatile uint32_t ulSeq;
  volatile int      iKind;     /* 1 begin, 2 stage, 3 end */
  volatile int      iLoad;
  volatile u64      tmMs;
  volatile u64      durMs;     /* end only */
  char              strStage[24];
};

struct JakWitnessCell {
  volatile uint32_t ulSeq;        /* bumped LAST on every stamp */
  volatile int      iWaypoint;    /* newest stamp, any layer */
  volatile u64      tmMs;
  volatile int      iEngWaypoint; /* newest ENGINE-layer stamp */
  volatile u64      tmEngMs;
  volatile uint32_t iFrames;      /* SWAP_RET stamps so far */
  volatile uint32_t iDraws;       /* SUBMIT stamps so far */
  volatile int      iRingHead;
  struct JakWRingEntry aRing[JAKW_RING];
  /* K2 payload (design 5.1): GK init fields, stored by the
   * gk_logf-site stamp call; valid once iGKInitSeen != 0. */
  volatile int      iGKInitSeen;
  volatile int      iGKSyms, iGKFuncs, iGKTypes, iGKFixups;
  volatile uint32_t ulGKStatics;
  /* K3 payload. */
  volatile int      iStaticsSeen;
  volatile int      iStaticsOk;
  volatile uint32_t ulStaticsBytes;
  /* K6 payload. */
  volatile int      iVerdict;
  /* Brackets (sec 5.2): current open bracket + event ring. */
  volatile int      iBrkOpen;
  volatile int      iBrkLoad;
  volatile u64      tmBrkBegin;
  char              strBrkStage[24];
  volatile uint32_t ulBrkSeq;     /* events ever recorded */
  volatile int      iBrkHead;
  struct JakWBrkEntry aBrk[JAKW_BRK_RING];
  /* Loader progress (loadProgress helper, sec 5.1/5.2). */
  volatile uint32_t ulProgDone, ulProgTotal;
  volatile u64      tmProgMs;
  char              strProgStage[24];
};
static struct JakWitnessCell jakw_cell;

static void jakw_copy_stage(volatile char* dst, const char* src)
{
  int i = 0;
  if (src) {
    for (; i < 23 && src[i]; i++) dst[i] = src[i];
  }
  dst[i] = 0;
}

/* The stamp core: plain stores, ring append, sequence LAST. */
static void jakw_stamp(int wp)
{
  struct JakWitnessCell* c = &jakw_cell;
  const u64 tm = jakw_now_ms();
  c->iWaypoint = wp;
  c->tmMs = tm;
  if (wp >= JAK_WP_FRAME_BEGIN && wp <= JAK_WP_SWAP_RET) {
    c->iEngWaypoint = wp;
    c->tmEngMs = tm;
    if (wp == JAK_WP_SWAP_RET) c->iFrames++;
  }
  if (wp == JAK_WP_SUBMIT) c->iDraws++;
  struct JakWRingEntry* e = &c->aRing[c->iRingHead];
  e->iWaypoint = wp;
  e->tmMs = tm;
  e->iFrames = c->iFrames;
  e->iDraws = c->iDraws;
  e->ulSeq = c->ulSeq + 1;
  c->iRingHead = (c->iRingHead + 1) % JAKW_RING;
  __sync_synchronize();
  c->ulSeq++;
}

void JakWitnessStamp(int wp) { jakw_stamp(wp); }

void JakWitnessGKInit(int syms, int funcs, int types,
                      unsigned long statics_bytes, int fixups)
{
  struct JakWitnessCell* c = &jakw_cell;
  c->iGKSyms = syms;
  c->iGKFuncs = funcs;
  c->iGKTypes = types;
  c->ulGKStatics = (uint32_t)statics_bytes;
  c->iGKFixups = fixups;
  __sync_synchronize();
  c->iGKInitSeen = 1;
  jakw_stamp(JAK_WP_GK_INIT);
}

void JakWitnessStaticsVerdict(int ok, unsigned long bytes)
{
  struct JakWitnessCell* c = &jakw_cell;
  c->iStaticsOk = ok;
  c->ulStaticsBytes = (uint32_t)bytes;
  __sync_synchronize();
  c->iStaticsSeen = 1;
  jakw_stamp(JAK_WP_STATICS);
}

void JakWitnessBootVerdict(int verdict_id)
{
  jakw_cell.iVerdict = verdict_id;
  jakw_stamp(JAK_WP_BOOT_VERDICT);
}

static void jakw_brk_event(int kind, int load_id, const char* stage,
                           u64 dur_ms)
{
  struct JakWitnessCell* c = &jakw_cell;
  struct JakWBrkEntry* e = &c->aBrk[c->iBrkHead];
  e->iKind = kind;
  e->iLoad = load_id;
  e->tmMs = jakw_now_ms();
  e->durMs = dur_ms;
  jakw_copy_stage(e->strStage, stage);
  e->ulSeq = c->ulBrkSeq + 1;
  c->iBrkHead = (c->iBrkHead + 1) % JAKW_BRK_RING;
  __sync_synchronize();
  c->ulBrkSeq++;
}

void JakWitnessLoadBegin(int load_id)
{
  struct JakWitnessCell* c = &jakw_cell;
  c->iBrkLoad = load_id;
  c->tmBrkBegin = jakw_now_ms();
  jakw_copy_stage(c->strBrkStage, "");
  __sync_synchronize();
  c->iBrkOpen = 1;
  jakw_brk_event(1, load_id, "", 0);
  jakw_stamp(JAK_WP_LOAD_BEGIN);
}

void JakWitnessLoadStage(int load_id, const char* stage)
{
  jakw_copy_stage(jakw_cell.strBrkStage, stage);
  jakw_brk_event(2, load_id, stage, 0);
}

void JakWitnessLoadEnd(int load_id)
{
  struct JakWitnessCell* c = &jakw_cell;
  const u64 dur = jakw_now_ms() - c->tmBrkBegin;
  c->iBrkOpen = 0;
  jakw_brk_event(3, load_id, "", dur);
  jakw_stamp(JAK_WP_LOAD_END);
}

void JakWitnessLoadProgress(const char* stage,
                            unsigned done, unsigned total)
{
  struct JakWitnessCell* c = &jakw_cell;
  c->ulProgDone = done;
  c->ulProgTotal = total;
  c->tmProgMs = jakw_now_ms();
  jakw_copy_stage(c->strProgStage, stage);
}

static const char* jakw_wp_name(int wp)
{
  switch (wp) {
    case JAK_WP_FRAME_BEGIN:  return "FRAME_BEGIN";
    case JAK_WP_RENDER_START: return "RENDER_START";
    case JAK_WP_RENDER_END:   return "RENDER_END";
    case JAK_WP_SWAP_CALL:    return "SWAP_CALL";
    case JAK_WP_SWAP_RET:     return "SWAP_RET";
    case JAK_WP_BEGINFRAME:   return "BEGINFRAME";
    case JAK_WP_SUBMIT:       return "SUBMIT";
    case JAK_WP_UPLOAD:       return "UPLOAD";
    case JAK_WP_REWIND:       return "REWIND";
    case JAK_WP_FENCE_IN:     return "FENCE_IN";
    case JAK_WP_FENCE_OUT:    return "FENCE_OUT";
    case JAK_WP_ENDFRAME:     return "ENDFRAME";
    case JAK_WP_BOOT:         return "BOOT";
    case JAK_WP_GK_INIT:      return "GK_INIT";
    case JAK_WP_STATICS:      return "STATICS_VERDICT";
    case JAK_WP_LOAD_BEGIN:   return "LOAD_BEGIN";
    case JAK_WP_LOAD_END:     return "LOAD_END";
    case JAK_WP_BOOT_VERDICT: return "BOOT_VERDICT";
    default:                  return "NONE";
  }
}

static const char* jakw_load_name(int id)
{
  switch (id) {
    case JAK_LOAD_KERNEL_CGO: return "KERNEL.CGO";
    case JAK_LOAD_GAME_CGO:   return "GAME.CGO";
    case JAK_LOAD_TITLE_DGO:  return "TITLE.DGO";
    case JAK_LOAD_HARNESS:    return "HARNESS";
    default:                  return "NONE";
  }
}

static const char* jakw_verdict_name(int id)
{
  switch (id) {
    case JAK_VERDICT_DISPLAY_LINKED:   return "DISPLAY-LOOP-LINKED";
    case JAK_VERDICT_PLAY_LINKED:      return "PLAY-LINKED";
    case JAK_VERDICT_NEED_PLAY:        return "NEED-PLAY";
    case JAK_VERDICT_NEED_ARM_OBJECTS: return "NEED-ARM-OBJECTS";
    case JAK_VERDICT_NO_EE:            return "NO-EE";
    case JAK_VERDICT_NEED_ISO:         return "NEED-ISO-EXTRACT";
    default:                           return "NONE";
  }
}

/* ---- sampler state ------------------------------------------------ */
static Thread jakw_thread = NULL;
static volatile int jakw_stop = 0;
static volatile int jakw_started = 0;
static int    jakw_build = 0;
static int    jakw_core = -1;
static Result jakw_res_core2 = 0, jakw_res_core1 = 0;
static FILE*  jakw_file = NULL;
static char   jakw_tag[24] = "JAK/?";

#if JAK_WITNESS_NET
static int    jakw_sock = -1;
static int    jakw_bound = 0;         /* bound to the witness port */
static int    jakw_soc_owned = 0;
static Result jakw_soc_rc = (Result)-1;
static struct sockaddr_in jakw_target;      /* current send target */
static struct sockaddr_in jakw_base_target; /* cfg / broadcast */
static int    jakw_adopted = 0;
static u64    jakw_last_beacon_ms = 0;
static long   jakw_net_sent = 0, jakw_net_failed = 0;
static int    jakw_net_errno = 0;     /* first failed send errno */
static int    jakw_cfg_port = JAKW_WITNESS_PORT;
static char   jakw_cfg_ip[64] = "255.255.255.255";
/* receive census (design 6.4): split by datagram class */
static unsigned long jakw_disc_total = 0;
static unsigned long jakw_disc_beacon = 0, jakw_disc_ack = 0,
                     jakw_disc_mode = 0, jakw_disc_other = 0;
static int    jakw_disc_seen_beacon = 0, jakw_disc_seen_ack = 0,
              jakw_disc_seen_mode = 0, jakw_disc_seen_other = 0;
#endif

/* One line, both channels, identical bytes. Sampler thread only. */
static void jakw_emit(const char* line)
{
  if (jakw_file) {
    fputs(line, jakw_file);
    fputc('\n', jakw_file);
    fflush(jakw_file);
  }
#if JAK_WITNESS_NET
  if (jakw_sock >= 0) {
    const int rc = sendto(jakw_sock, line, strlen(line), 0,
                          (struct sockaddr*)&jakw_target,
                          sizeof(jakw_target));
    if (rc >= 0) jakw_net_sent++;
    else {
      jakw_net_failed++;
      if (jakw_net_errno == 0) jakw_net_errno = errno;
    }
  }
#endif
}

#if JAK_WITNESS_NET
/* Optional override (design 6.4): sdmc:/jak3ds/witness.cfg with
 * ip= / port= lines. Never required, never on a test card. */
static void jakw_read_cfg(void)
{
  char path[128];
  snprintf(path, sizeof(path), "%s/witness.cfg", JAKW_SD_ROOT);
  FILE* f = fopen(path, "rt");
  if (!f) return;
  char buf[128];
  while (fgets(buf, sizeof(buf), f)) {
    char* eq = strchr(buf, '=');
    if (!eq) continue;
    *eq = 0;
    char* val = eq + 1;
    char* nl = strpbrk(val, "\r\n");
    if (nl) *nl = 0;
    if (strcmp(buf, "ip") == 0 && val[0]) {
      strncpy(jakw_cfg_ip, val, sizeof(jakw_cfg_ip) - 1);
      jakw_cfg_ip[sizeof(jakw_cfg_ip) - 1] = 0;
    } else if (strcmp(buf, "port") == 0) {
      const int p = atoi(val);
      if (p > 0 && p < 65536) jakw_cfg_port = p;
    }
  }
  fclose(f);
}

/* Net-up, one ladder step per call (sampler thread). Steps:
 * socinit -> socket -> bind. Every failure emits its W31NETERR
 * line with step + errno/Result and is retried by the sampler on
 * the ladder cadence; nothing here blocks or is fatal. Stream is
 * ON by construction the moment the socket exists (design 6.3). */
static int  jakw_net_step = 0;   /* 0 socinit, 1 socket, 2 bind, 3 up */
static int  jakw_net_attempt = 0;
static void jakw_net_ladder(void)
{
  char line[256];
  if (jakw_net_step == 0) {
    static u32* soc_buf = NULL;  /* kept for process life */
    if (!soc_buf) soc_buf = (u32*)memalign(0x1000, 0x100000);
    jakw_soc_rc = soc_buf ? socInit(soc_buf, 0x100000) : (Result)-1;
    if (R_SUCCEEDED(jakw_soc_rc)) jakw_soc_owned = 1;
    /* Whether or not OUR socInit won, the socket attempt is the
     * operative test (reference precedent). */
    jakw_net_step = 1;
  }
  if (jakw_net_step == 1) {
    const int s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0) {
      jakw_net_attempt++;
      snprintf(line, sizeof(line),
        "%s W31NETERR attempt=%d step=socket errno=%d (%s) "
        "socInit rc=%08lx -- retrying, file channel continues",
        jakw_tag, jakw_net_attempt, errno, strerror(errno),
        (unsigned long)jakw_soc_rc);
      jakw_emit(line);
      return;
    }
    int bc = 1;
    setsockopt(s, SOL_SOCKET, SO_BROADCAST, &bc, sizeof(bc));
    const int fl = fcntl(s, F_GETFL, 0);
    if (fl >= 0) fcntl(s, F_SETFL, fl | O_NONBLOCK);
    jakw_sock = s;
    jakw_net_step = 2;
  }
  if (jakw_net_step == 2) {
    struct sockaddr_in bind_addr;
    memset(&bind_addr, 0, sizeof(bind_addr));
    bind_addr.sin_family = AF_INET;
    bind_addr.sin_port = htons((u16)jakw_cfg_port);
    bind_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(jakw_sock, (struct sockaddr*)&bind_addr,
             sizeof(bind_addr)) < 0) {
      jakw_net_attempt++;
      snprintf(line, sizeof(line),
        "%s W31NETERR attempt=%d step=bind errno=%d (%s) -- "
        "stream sends, discovery deaf until bound",
        jakw_tag, jakw_net_attempt, errno, strerror(errno));
      jakw_emit(line);
      return;  /* stay on step 2; the socket still sends */
    }
    jakw_bound = 1;
    jakw_net_step = 3;
  }
}

static void jakw_target_str(char* out, size_t n)
{
  char ip[32];
  inet_ntop(AF_INET, &jakw_target.sin_addr, ip, sizeof(ip));
  snprintf(out, n, "%s:%d%s", ip,
           (int)ntohs(jakw_target.sin_port),
           jakw_adopted ? "(adopted)" : "(base)");
}

/* Discovery drain (design 6.4): at most 4 datagrams per wake,
 * non-blocking. Classes: beacon / ack / mode / other. A beacon's
 * source is adopted verbatim as the unicast target; ~10 s of
 * beacon silence reverts to the base target. Back-channel
 * datagrams are hints only -- counted and receipted, never
 * acted on (this build has no frame sender). */
static void jakw_disc_drain(u64 now_ms)
{
  if (jakw_sock < 0 || !jakw_bound) return;
  for (int i = 0; i < 4; i++) {
    char buf[256];
    struct sockaddr_in src;
    socklen_t slen = sizeof(src);
    const int rc = recvfrom(jakw_sock, buf, sizeof(buf) - 1, 0,
                            (struct sockaddr*)&src, &slen);
    if (rc < 0) break;  /* EAGAIN: drained */
    buf[rc] = 0;
    jakw_disc_total++;
    int cls = 3;  /* other */
    if (strncmp(buf, "W2BEACON", 8) == 0) cls = 0;
    else if (strstr(buf, "W2ACK"))  cls = 1;
    else if (strstr(buf, "W2MODE")) cls = 2;
    /* first tag = first whitespace-delimited token */
    char tag[28];
    int ti = 0;
    while (buf[ti] && buf[ti] != ' ' && buf[ti] != '\n' &&
           buf[ti] != '\r' && ti < 27) { tag[ti] = buf[ti]; ti++; }
    tag[ti] = 0;
    char line[256];
    if (cls == 0) {
      jakw_disc_beacon++;
      jakw_last_beacon_ms = now_ms;
      if (!jakw_disc_seen_beacon) {
        jakw_disc_seen_beacon = 1;
        snprintf(line, sizeof(line),
          "%s W31DISC first class=beacon tag=%s count=%lu",
          jakw_tag, tag, jakw_disc_beacon);
        jakw_emit(line);
      }
      if (!jakw_adopted ||
          src.sin_addr.s_addr != jakw_target.sin_addr.s_addr ||
          src.sin_port != jakw_target.sin_port) {
        jakw_target = src;
        jakw_adopted = 1;
        char tgt[48];
        jakw_target_str(tgt, sizeof(tgt));
        snprintf(line, sizeof(line),
          "%s W31DISC adopt tgt=%s (beacon source)", jakw_tag, tgt);
        jakw_emit(line);
      }
    } else if (cls == 1) {
      jakw_disc_ack++;
      if (!jakw_disc_seen_ack) {
        jakw_disc_seen_ack = 1;
        snprintf(line, sizeof(line),
          "%s W31DISC first class=ack tag=%s count=%lu",
          jakw_tag, tag, jakw_disc_ack);
        jakw_emit(line);
      }
    } else if (cls == 2) {
      jakw_disc_mode++;
      if (!jakw_disc_seen_mode) {
        jakw_disc_seen_mode = 1;
        snprintf(line, sizeof(line),
          "%s W31DISC first class=mode tag=%s count=%lu",
          jakw_tag, tag, jakw_disc_mode);
        jakw_emit(line);
      }
    } else {
      jakw_disc_other++;
      if (!jakw_disc_seen_other) {
        jakw_disc_seen_other = 1;
        snprintf(line, sizeof(line),
          "%s W31DISC first class=other tag=%s count=%lu",
          jakw_tag, tag, jakw_disc_other);
        jakw_emit(line);
      }
    }
  }
  if (jakw_adopted &&
      now_ms - jakw_last_beacon_ms > 10000) {
    jakw_target = jakw_base_target;
    jakw_adopted = 0;
    char line[192];
    snprintf(line, sizeof(line),
      "%s W31DISC revert tgt=base (beacon silent 10 s)", jakw_tag);
    jakw_emit(line);
  }
}
#endif /* JAK_WITNESS_NET */

/* ---- the sampler -------------------------------------------------- */
static void jakw_sampler(void* arg)
{
  (void)arg;
  char path[128];
  snprintf(path, sizeof(path), "%s/jak-%d-witness.log",
           JAKW_SD_ROOT, jakw_build);
  jakw_file = fopen(path, "wt");
#if JAK_WITNESS_NET
  jakw_read_cfg();
  memset(&jakw_base_target, 0, sizeof(jakw_base_target));
  jakw_base_target.sin_family = AF_INET;
  jakw_base_target.sin_port = htons((u16)jakw_cfg_port);
  jakw_base_target.sin_addr.s_addr = inet_addr(jakw_cfg_ip);
  jakw_target = jakw_base_target;
  jakw_net_ladder();  /* first attempt now; ladder retries in-loop */
#endif
  {
    char line[320];
    snprintf(line, sizeof(line),
      "%s W31HEAD file=%s core=%d res2=%08lx res1=%08lx t=%llu "
      "build=%d clock=svcGetSystemTick",
      jakw_tag, path, jakw_core,
      (unsigned long)jakw_res_core2, (unsigned long)jakw_res_core1,
      (unsigned long long)jakw_now_ms(), jakw_build);
    jakw_emit(line);
#if JAK_WITNESS_NET
    if (jakw_sock >= 0) {
      char tgt[48];
      jakw_target_str(tgt, sizeof(tgt));
      snprintf(line, sizeof(line),
        "%s W31NET stream=on socInit=%s tgt=%s bound=%d",
        jakw_tag, jakw_soc_owned ? "ok" : "not-owned",
        tgt, jakw_bound);
    } else {
      snprintf(line, sizeof(line),
        "%s W31NET stream=off reason=socket-not-open "
        "(ladder retrying) socInit rc=%08lx -- file channel only",
        jakw_tag, (unsigned long)jakw_soc_rc);
    }
    jakw_emit(line);
#else
    snprintf(line, sizeof(line),
      "%s W31NET compiled out (JAK_WITNESS_NET=0) -- "
      "file channel only", jakw_tag);
    jakw_emit(line);
#endif
  }

  uint32_t last_frames = 0xFFFFFFFFu;
  uint32_t last_switches = 0;
  uint32_t last_brk_seq = 0;
  int ring_dumped = 0;
  int net_err_printed = 0;
#if JAK_WITNESS_NET
  /* if the socket was not open for the header's W31NET line, the
   * stream=on line is still owed when the ladder gets it open */
  int stream_line_printed = (jakw_sock >= 0);
#else
  int stream_line_printed = 1;
#endif
  unsigned long samples = 0;
  char last_prog_stage[24] = "";

  while (!jakw_stop) {
    svcSleepThread(250000000LL);  /* 250 ms */
    if (jakw_stop) break;
    samples++;
#if JAK_WITNESS_NET
    /* ladder cadence: every wake until up, attempts are named */
    if (jakw_net_step < 3 && (jakw_net_attempt == 0 ||
        (jakw_net_attempt <= 30 && (samples % 4) == 0) ||
        (samples % 20) == 0)) {
      const int was = jakw_sock;
      jakw_net_ladder();
      if (jakw_sock >= 0 && was < 0 && !stream_line_printed) {
        stream_line_printed = 1;
        char line[256];
        char tgt[48];
        jakw_target_str(tgt, sizeof(tgt));
        snprintf(line, sizeof(line),
          "%s W31NET stream=on (ladder attempt=%d) tgt=%s bound=%d",
          jakw_tag, jakw_net_attempt, tgt, jakw_bound);
        jakw_emit(line);
      }
    }
#endif
    /* snapshot the cell (double-read the sequence; two retries,
     * then accept -- a torn snapshot costs one line, never a
     * hang; design 4: snapshot retries bounded (2)) */
    struct JakWitnessCell snap;
    for (int i = 0; i < 2; i++) {
      const uint32_t before = jakw_cell.ulSeq;
      memcpy(&snap, (const void*)&jakw_cell, sizeof(snap));
      if (snap.ulSeq == before) break;
    }
    const u64 now = jakw_now_ms();
    const u64 dwell = (now >= snap.tmMs) ? now - snap.tmMs : 0;
    const u64 engdwell =
      (snap.tmEngMs > 0 && now >= snap.tmEngMs) ? now - snap.tmEngMs : 0;

#if JAK_WITNESS_NET
    jakw_disc_drain(now);
#endif

    /* bracket events: drained in order, always emitted */
    while (last_brk_seq < snap.ulBrkSeq) {
      last_brk_seq++;
      const struct JakWBrkEntry* e =
        &snap.aBrk[(last_brk_seq - 1) % JAKW_BRK_RING];
      if (e->ulSeq != last_brk_seq) break;  /* lapped: accept loss */
      char line[256];
      if (e->iKind == 1) {
        snprintf(line, sizeof(line), "%s W31LOAD begin load=%s t=%llu",
                 jakw_tag, jakw_load_name(e->iLoad),
                 (unsigned long long)e->tmMs);
      } else if (e->iKind == 2) {
        snprintf(line, sizeof(line),
                 "%s W31LOAD stage load=%s stage=%s t=%llu",
                 jakw_tag, jakw_load_name(e->iLoad), e->strStage,
                 (unsigned long long)e->tmMs);
      } else {
        snprintf(line, sizeof(line),
                 "%s W31LOAD end load=%s dur=%llu t=%llu",
                 jakw_tag, jakw_load_name(e->iLoad),
                 (unsigned long long)e->durMs,
                 (unsigned long long)e->tmMs);
      }
      jakw_emit(line);
    }

    /* loader stage changes ride W31LOAD too (sec 5.2) */
    if (snap.strProgStage[0] &&
        strcmp(snap.strProgStage, last_prog_stage) != 0) {
      char line[256];
      snprintf(line, sizeof(line),
               "%s W31LOAD stage load=%s stage=%s prog=%lu/%lu",
               jakw_tag, jakw_load_name(JAK_LOAD_HARNESS),
               snap.strProgStage,
               (unsigned long)snap.ulProgDone,
               (unsigned long)snap.ulProgTotal);
      jakw_emit(line);
      strncpy(last_prog_stage, snap.strProgStage,
              sizeof(last_prog_stage) - 1);
      last_prog_stage[sizeof(last_prog_stage) - 1] = 0;
    }

    /* heartbeat discrimination (design 5.1): LOAD while a bracket
     * is open -- a bracketed load never reads STILL/CRASHED;
     * FLOW when the frame counter advanced; MOVE when the kernel
     * scheduler still switches under a still frame path; else
     * STILL. Movement counts only as read here, after the stamp
     * path's last progress (kit evidence rule). */
    const uint32_t switches = gk_switches();
    const char* live;
    if (snap.iBrkOpen) live = "LOAD";
    else if (snap.iFrames != last_frames) live = "FLOW";
    else if (switches != last_switches) live = "MOVE";
    else live = "STILL";
    if (snap.iFrames != last_frames) {
      last_frames = snap.iFrames;
      ring_dumped = 0;  /* engine moved: re-arm the ring dump */
    }
    last_switches = switches;

    const int parked = (engdwell >= 1000);
    if (!parked && strcmp(live, "FLOW") == 0 && (samples % 20) != 0)
      continue;  /* flowing: 5 s heartbeat cadence */
    {
      uint32_t susp = 0, thr = 0, exits = 0;
      gk_stats(&susp, &thr, &exits);
      char line[512];
      char tgt[48] = "-";
#if JAK_WITNESS_NET
      jakw_target_str(tgt, sizeof(tgt));
#endif
      snprintf(line, sizeof(line),
        "%s W31 t=%llu seq=%lu wp=%s(%d) dwell=%llu "
        "engwp=%s(%d) engdwell=%llu frames=%lu "
        "draws=%lu live=%s load=%s:%s prog=%lu/%lu "
        "gk={syms=%d funcs=%d types=%d statics=%lu fixups=%d "
        "verdict=%s statics_ok=%d sw=%lu rec=%lu susp=%lu thr=%lu "
        "exits=%lu} net=%ld/%ld discrx=%lu(b%lu a%lu m%lu o%lu) "
        "tgt=%s",
        jakw_tag, (unsigned long long)now,
        (unsigned long)snap.ulSeq,
        jakw_wp_name(snap.iWaypoint), snap.iWaypoint,
        (unsigned long long)dwell,
        jakw_wp_name(snap.iEngWaypoint), snap.iEngWaypoint,
        (unsigned long long)engdwell,
        (unsigned long)snap.iFrames,
        (unsigned long)snap.iDraws,
        live,
        jakw_load_name(snap.iBrkOpen ? snap.iBrkLoad : JAK_LOAD_NONE),
        snap.iBrkOpen ? snap.strBrkStage : "-",
        (unsigned long)snap.ulProgDone,
        (unsigned long)snap.ulProgTotal,
        snap.iGKInitSeen ? snap.iGKSyms : -1,
        snap.iGKInitSeen ? snap.iGKFuncs : -1,
        snap.iGKInitSeen ? snap.iGKTypes : -1,
        (unsigned long)snap.ulGKStatics,
        snap.iGKInitSeen ? snap.iGKFixups : -1,
        jakw_verdict_name(snap.iVerdict),
        snap.iStaticsSeen ? snap.iStaticsOk : -1,
        (unsigned long)switches,
        (unsigned long)gk_recycles(),
        (unsigned long)susp, (unsigned long)thr,
        (unsigned long)exits,
#if JAK_WITNESS_NET
        jakw_net_sent, jakw_net_failed,
        jakw_disc_total, jakw_disc_beacon, jakw_disc_ack,
        jakw_disc_mode, jakw_disc_other,
#else
        -1L, -1L, 0UL, 0UL, 0UL, 0UL, 0UL,
#endif
        tgt);
      jakw_emit(line);
    }
#if JAK_WITNESS_NET
    /* name the stream's first send failure exactly once */
    if (jakw_net_errno != 0 && !net_err_printed) {
      net_err_printed = 1;
      char line[256];
      snprintf(line, sizeof(line),
        "%s W31NETERR first sendto failed errno=%d (%s) -- "
        "stream degraded, file channel continues",
        jakw_tag, jakw_net_errno, strerror(jakw_net_errno));
      jakw_emit(line);
    }
#endif
    /* the road into the park: once per episode at 2 s of engine
     * stillness, dump the transition ring oldest -> newest */
    if (engdwell >= 2000 && !ring_dumped) {
      ring_dumped = 1;
      for (int k = 0; k < JAKW_RING; k++) {
        const int slot = (snap.iRingHead + k) % JAKW_RING;
        const struct JakWRingEntry* e = &snap.aRing[slot];
        if (e->ulSeq == 0) continue;
        char line[256];
        snprintf(line, sizeof(line),
          "%s W31RING seq=%lu wp=%s(%d) t=%llu frames=%lu draws=%lu",
          jakw_tag, (unsigned long)e->ulSeq,
          jakw_wp_name(e->iWaypoint), e->iWaypoint,
          (unsigned long long)e->tmMs,
          (unsigned long)e->iFrames, (unsigned long)e->iDraws);
        jakw_emit(line);
      }
    }
  }

  {
    char line[256];
#if JAK_WITNESS_NET
    const long end_sent = jakw_net_sent, end_failed = jakw_net_failed;
    const unsigned long end_disc = jakw_disc_total;
#else
    const long end_sent = -1, end_failed = -1;
    const unsigned long end_disc = 0;
#endif
    snprintf(line, sizeof(line),
      "%s W31END t=%llu seq=%lu net=%ld/%ld discrx=%lu",
      jakw_tag, (unsigned long long)jakw_now_ms(),
      (unsigned long)jakw_cell.ulSeq,
      end_sent, end_failed, end_disc);
    jakw_emit(line);  /* emit BEFORE the socket closes */
#if JAK_WITNESS_NET
    if (jakw_sock >= 0) { close(jakw_sock); jakw_sock = -1; }
    if (jakw_soc_owned) { socExit(); jakw_soc_owned = 0; }
#endif
  }
  if (jakw_file) { fclose(jakw_file); jakw_file = NULL; }
}

static void jakw_probe_fn(void* arg)
{
  (void)arg;
  svcExitThread();  /* exits as soon as it is scheduled once */
}

/* One raw throwaway create attempt on `core` (the tree's own
 * affinityTryCreate shape): success means the kernel grants a
 * thread there. The wait is bounded so a granted-but-never-
 * scheduled probe cannot hang the boot. */
static Result jakw_try_create(int core, s32 prio)
{
  void* stack = memalign(8, 8192);
  if (!stack) return (Result)-1;
  Handle h = 0;
  const Result res = svcCreateThread(
    &h, jakw_probe_fn, 0, (u32*)((u8*)stack + 8192), prio, core);
  if (R_SUCCEEDED(res)) {
    svcWaitSynchronization(h, 200000000LL);  /* 200 ms bound */
    svcCloseHandle(h);
  }
  free(stack);
  return res;
}

void JakWitnessInit(int build_num)
{
  if (jakw_started) return;
  jakw_started = 1;
  jakw_build = build_num;
  snprintf(jakw_tag, sizeof(jakw_tag), "JAK/%d", build_num);
  jakw_stop = 0;

  /* Core probe (design 4, HARD): raw svcCreateThread attempts,
   * 2 -> 1 -> 0, every refusal Result kept for the header line.
   * The probe is a THROWAWAY create per core -- the tree's own
   * precedent (main.c affinityTryCreate) -- and it completes
   * BEFORE the sampler exists, so the header fields the sampler
   * prints are already final when it reads them (a probe that
   * IS the sampler races its own header). The probe stays raw
   * because its Results ARE the product.
   *
   * B70 AMENDMENT (B69 Azahar gate conviction): the SAMPLER is
   * created with libctru threadCreate on the probed core, NOT
   * by raw svcCreateThread. A raw thread carries no per-thread
   * reent structure, so the sampler's first reent-needing libc
   * calls (snprintf + fopen, its first acts) ran
   * __syscall_getreent and svcBreak'd -- B69 died seconds into
   * boot in Azahar and would have died identically on
   * hardware. threadCreate installs the reent/TLS the sampler
   * needs (and is what the Sam and JK clients always did).
   * threadCreate hides its own failure behind NULL; the
   * probe's recorded Results remain the header's evidence,
   * and a NULL here falls through to the next probed core.
   * Priority = the creating thread's, per the kit. */
  s32 prio = 0x30;
  svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
  static const int cores[3] = { 2, 1, 0 };
  for (int i = 0; i < 3; i++) {
    const Result probe = jakw_try_create(cores[i], prio);
    if (cores[i] == 2) jakw_res_core2 = probe;
    if (cores[i] == 1) jakw_res_core1 = probe;
    if (!R_SUCCEEDED(probe)) continue;
    Thread t = threadCreate(jakw_sampler, NULL, 256 * 1024,
                            prio, cores[i], false);
    if (t) {
      jakw_thread = t;
      jakw_core = cores[i];
      return;
    }
  }
  /* No core granted the sampler: the witness is off, the game is
   * untouched. The header line never prints; the absence is the
   * record (main's log carries the boot without it). */
  jakw_core = -1;
}

void JakWitnessShutdown(void)
{
  if (!jakw_thread) return;
  jakw_stop = 1;
  threadJoin(jakw_thread, 2000000000ULL);  /* 2 s bound */
  threadFree(jakw_thread);
  jakw_thread = NULL;
}

#else  /* JAK_WITNESS == 0: stripped build -- empty entry points */
void JakWitnessStamp(int wp) { (void)wp; }
void JakWitnessGKInit(int s, int f, int t, unsigned long b, int x)
{ (void)s; (void)f; (void)t; (void)b; (void)x; }
void JakWitnessStaticsVerdict(int ok, unsigned long b)
{ (void)ok; (void)b; }
void JakWitnessBootVerdict(int v) { (void)v; }
void JakWitnessLoadBegin(int id) { (void)id; }
void JakWitnessLoadStage(int id, const char* s) { (void)id; (void)s; }
void JakWitnessLoadEnd(int id) { (void)id; }
void JakWitnessLoadProgress(const char* s, unsigned d, unsigned t)
{ (void)s; (void)d; (void)t; }
void JakWitnessInit(int build_num) { (void)build_num; }
void JakWitnessShutdown(void) {}
#endif /* JAK_WITNESS */
