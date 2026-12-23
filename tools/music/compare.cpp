// Plays one of the disc's music files through OpenGOAL's own 989snd player
// (compiled from the pinned checkout by compare.sh, nothing copied) and
// through the port's (gk-native-music-core.c), driven the same way the
// game's overlord drives the library, and compares what comes out.
//
//   compare FILE.MUS [seconds] [flava] [WAV prefix]
//
// With a prefix it also writes PREFIX-game.wav and PREFIX-port.wav, to be
// listened to. Both are made from the disc's file: keep them out of Git.
// One line per file; "ok" needs the two to be as loud as each other within
// 1 dB and their 50 ms loudness curves to follow each other (0.95). The two
// are not sample for sample the same: the port interpolates with a cubic, a
// layer of adaptive music may start one 4 ms tick apart, and OpenGOAL never
// runs out of voices.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "game/sound/989snd/player.h"

extern "C" {
#include "../../source-64966/source/gk-native-music-core.h"
}

// ---- cubeb, only as far as Player uses it: keep the callback, call it here
static cubeb_data_callback s_cb;
static void* s_user;
extern "C" {
int cubeb_init(cubeb** c, char const*, char const*) { *c = (cubeb*)&s_cb; return CUBEB_OK; }
int cubeb_get_min_latency(cubeb*, cubeb_stream_params*, uint32_t* l) { *l = 512; return CUBEB_OK; }
int cubeb_stream_init(cubeb*, cubeb_stream** s, char const*, cubeb_devid, cubeb_stream_params*, cubeb_devid,
                      cubeb_stream_params*, unsigned int, cubeb_data_callback cb, cubeb_state_callback, void* user) {
  s_cb = cb; s_user = user; *s = (cubeb_stream*)&s_user; return CUBEB_OK;
}
int cubeb_stream_start(cubeb_stream*) { return CUBEB_OK; }
int cubeb_stream_stop(cubeb_stream*) { return CUBEB_OK; }
void cubeb_stream_destroy(cubeb_stream*) {}
void cubeb_destroy(cubeb*) {}
}

[[noreturn]] void private_assert_failed(const char* expr, const char* file, int line, const char*, const char*) {
  fprintf(stderr, "OpenGOAL's code stopped: %s (%s:%d)\n", expr, file, line);
  exit(3);
}

// the overlord's pan table, as jak1/ssound.cpp fills it
static snd::VolPair s_pan[361];
static void fill_pan() {
  for (int i = 0; i < 91; i++) {
    s16 of = (s16)(((i * 0x33ff) / 0x5a) + 0xc00);
    s16 rr = (s16)(((i * -0x2800) / 0x5a) + 0x3400);
    s16 rl = (s16)(((i * -0xbff) / 0x5a) + 0x3fff);
    s_pan[90 - i].left = 0x3FFF;
    s_pan[180 - i].left = of;
    s_pan[270 - i].left = rr;
    s_pan[360 - i].left = rl;
    s_pan[i].right = of;
    s_pan[90 + i].right = 0x3FFF;
    s_pan[180 + i].right = rl;
    s_pan[270 + i].right = rr;
  }
}

static void wav(const std::string& path, const std::vector<int16_t>& s) {
  FILE* f = fopen(path.c_str(), "wb");
  if (!f) { perror(path.c_str()); return; }
  uint32_t n = (uint32_t)(s.size() * 2);
  uint32_t h[11] = {0x46464952, 36 + n, 0x45564157, 0x20746d66, 16, 0x00020001, 48000, 192000, 0x00100004, 0x61746164, n};
  fwrite(h, 1, 44, f);
  fwrite(s.data(), 2, s.size(), f);
  fclose(f);
}

int main(int argc, char** argv) {
  if (argc < 2) { fprintf(stderr, "usage: compare FILE.MUS [seconds] [flava] [WAV prefix]\n"); return 2; }
  const unsigned seconds = argc > 2 ? (unsigned)atoi(argv[2]) : 60;
  const unsigned flava = argc > 3 ? (unsigned)atoi(argv[3]) : 0;
  FILE* f = fopen(argv[1], "rb");
  if (!f) { perror(argv[1]); return 2; }
  std::vector<uint8_t> file;
  uint8_t tmp[65536];
  for (size_t n; (n = fread(tmp, 1, sizeof tmp, f)) > 0;) file.insert(file.end(), tmp, tmp + n);
  fclose(f);
  const char* base = strrchr(argv[1], '/');
  base = base ? base + 1 : argv[1];

  GkMusBank bank;
  if (!gk_mus_open(&bank, file.data(), file.size())) { printf("%-14s REFUSED by the port\n", base); return 1; }
  static GkMusPlayer port;
  gk_mus_init(&port);

  fill_pan();
  snd::Player game;
  game.SetPanTable(s_pan);
  game.SetPlaybackMode(2);
  auto handle = game.LoadBank(std::span<u8>(file.data(), file.size()));
  if (!handle) { printf("%-14s REFUSED by OpenGOAL's player\n", base); return 1; }
  game.SetMasterVolume(1, 0x400);
  game.SetMasterVolume(2, 0x400);
  const u32 id = game.PlaySound(handle, 0, 0x400, -1, 0, 0);
  const bool started = gk_mus_play(&port, &bank, 0, 0x400, GK_MUS_PAN_RESET);
  if (!id || !started) { printf("%-14s NOT STARTED game=%d port=%d\n", base, id != 0, started); return 1; }

  std::vector<int16_t> a, b;  // game, port
  unsigned ended_game = 0, ended_port = 0;
  // every 1/60 s what RPC_Player does on each call: pan 0, volume kept, the
  // flava in register 0
  for (unsigned v = 0; v < seconds * 60; ++v) {
    if (game.SoundStillActive(id)) {
      game.SetSoundVolPan(id, 0x7fffffff, 0);
      game.SetSoundReg(id, 0, (u8)flava);
    } else if (!ended_game) ended_game = v + 1;
    if (port.playing) {
      gk_mus_set_volpan(&port, GK_MUS_VOL_KEEP, 0);
      gk_mus_set_register(&port, 0, (uint8_t)flava);
    } else if (!ended_port) ended_port = v + 1;
    const size_t at = a.size();
    a.resize(at + 1600);
    b.resize(at + 1600);
    s_cb((cubeb_stream*)&s_user, s_user, nullptr, &a[at], 800);
    gk_mus_render(&port, &b[at], 800);
  }

  // OpenGOAL's synth multiplies its mix by the SPU2 master volume register's
  // raw bits (0x3fff of 0x8000), which halves it; the SPU2 takes 0x3fff as
  // full, and so does the port
  for (auto& x : a) x = (int16_t)std::max(-32768, std::min(32767, 2 * x));

  // loudness, 50 ms at a time, both sides
  double ea = 0, eb = 0, saa = 0, sbb = 0, sab = 0, ma = 0, mb = 0, worst = 0;
  unsigned worst_at = 0;
  std::vector<double> ra, rb;
  for (size_t w = 0; w + 4800 <= a.size(); w += 4800)
    for (int ch = 0; ch < 2; ++ch) {
      double x = 0, y = 0;
      for (size_t i = w + ch; i < w + 4800; i += 2) { x += (double)a[i] * a[i]; y += (double)b[i] * b[i]; }
      ea += x; eb += y;
      ra.push_back(sqrt(x / 2400)); rb.push_back(sqrt(y / 2400));
    }
  for (size_t i = 0; i < ra.size(); ++i) { ma += ra[i]; mb += rb[i]; }
  ma /= ra.size(); mb /= rb.size();
  for (size_t i = 0; i < ra.size(); ++i) {
    saa += (ra[i] - ma) * (ra[i] - ma); sbb += (rb[i] - mb) * (rb[i] - mb); sab += (ra[i] - ma) * (rb[i] - mb);
    const double d = fabs(ra[i] - rb[i]);
    if (d > worst) { worst = d; worst_at = (unsigned)(i / 2); }
  }
  const double corr = saa > 0 && sbb > 0 ? sab / sqrt(saa * sbb) : (ma == mb ? 1 : 0);
  const double db = ea > 0 && eb > 0 ? 10 * log10(eb / ea) : (ea == eb ? 0 : 99);
  const bool sound = ea > 0 && eb > 0;
  const bool ok = sound && fabs(db) < 1 && corr > 0.95 && !port.stats.bad_events && !port.stats.decode_errors &&
                  (ended_game == 0) == (ended_port == 0);
  const GkMusStats& s = port.stats;
  printf("%-14s flava=%-3u %-4s rms game=%.0f port=%.0f (%+.2f dB) curve=%.4f worst=%.0f@%.2fs %s segments=%u notes=%u "
         "peak=%u steals=%u cut=%u ame=%u loops=%u bad=%u cc_other=%u decode_err=%u reverb_only=%u ended=%u/%u\n",
         base, flava, ok ? "ok" : "DIFF", sqrt(ea / a.size()), sqrt(eb / b.size()), db, corr, worst, worst_at * 0.05,
         bank.multi ? "adaptive" : "midi", s.segments_started, s.notes, s.voices_peak, s.steals, s.cut, s.ame_ops,
         s.loops, s.bad_events, s.controllers_other, s.decode_errors, s.reverb_only, ended_game, ended_port);
  if (argc > 4) { wav(std::string(argv[4]) + "-game.wav", a); wav(std::string(argv[4]) + "-port.wav", b); }
  return ok ? 0 : 1;
}
