// The port's sound effects (gk-native-sfx-core.c) against OpenGOAL's own
// code, compiled from the pinned checkout by sfx_compare.sh (nothing
// copied): its 989snd library and the overlord's sound list and falloff.
//
//   sfx_compare --random COUNT [FIRST SEED]   made-up banks and commands
//   sfx_compare FILE.SBK [seconds] [WAV prefix]   each sound of a disc bank
//
// Random mode sends both the same game commands (play, move, fade, pause,
// stop, volumes, the ear) on banks of random grain programs and compares the
// state of every sound after every frame: what runs, its grain, volume, pan,
// pitch, registers, children, and each voice's level, pitch and envelope.
// File mode plays each sound for a while, moving round the ear, and compares
// loudness as compare.cpp does for the music. WAVs made from a disc's bank
// stay out of Git.
//
// Known, wanted differences: OpenGOAL never runs out of voices (the overlord
// gives the effects 32), builds a sound before it checks its instance limit,
// and forgets
// a voice's newer volume and pitch across a pause or a change of its group's volume.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <random>
#include <span>
#include <string>
#include <variant>
#include <vector>
#include <array>
#include <forward_list>
#include <fstream>
#include <stdexcept>

#include "fmt/format.h"
#define private public
#define protected public
#include "game/sound/989snd/blocksound_handler.h"
#include "game/sound/989snd/player.h"
#undef private
#undef protected
#include "game/overlord/jak1/ssound.h"
#include "game/runtime.h"

extern "C" {
#include "../../source-64966/source/gk-native-sfx-core.h"
}
#include "sbk_make.h"

// ---- the parts of the PC build this leaves out
GameVersion g_game_version = GameVersion::Jak1;
s32 gVoice = 0, gMusicTweak = 0x80;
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
int32_t gk_sfx_rand(GkSfx*) { return rand(); }  // both draw from the C library's
}
[[noreturn]] void private_assert_failed(const char* expr, const char* file, int line, const char*, const char*) {
  fprintf(stderr, "OpenGOAL's code stopped: %s (%s:%d)\n", expr, file, line);
  exit(3);
}

// ---- the library's calls, onto its own player
static std::unique_ptr<snd::Player> game;
void snd_StartSoundSystem() { game = std::make_unique<snd::Player>(); }
s32 snd_GetTick() { return game->GetTick(); }
void snd_RegisterIOPMemAllocator(AllocFun, FreeFun) {}
int snd_LockVoiceAllocator(bool) { return 0; }
void snd_UnlockVoiceAllocator() {}
s32 snd_ExternVoiceAlloc(s32, s32) { return 0; }
u32 snd_SRAMMalloc(u32) { return 0; }
void snd_SetMixerMode(s32, s32) {}
void snd_SetGroupVoiceRange(s32, s32, s32) {}
void snd_SetReverbDepth(s32, s32, s32) {}
void snd_SetReverbType(s32, s32) {}
void snd_SetPanTable(s16* t) { game->SetPanTable((snd::VolPair*)t); }
void snd_SetPlayBackMode(s32 m) { game->SetPlaybackMode(m); }
s32 snd_SoundIsStillPlaying(s32 h) { return game->SoundStillActive(h) ? h : 0; }
void snd_StopSound(s32 h) { game->StopSound(h); }
u32 snd_GetSoundID(s32 h) { return game->GetSoundID(h); }
void snd_SetSoundVolPan(s32 h, s32 v, s32 p) { game->SetSoundVolPan(h, v, p); }
void snd_SetMasterVolume(s32 g, s32 v) { game->SetMasterVolume(g, v); }

namespace iop { s32 CreateSema(SemaParam*) { return 1; } }

static SoundBank s_bank;

// OpenGOAL gives a voice back the volume it started with when a group's
// volume changes; the comparison needs the one it has now.
static void refresh_volumes(snd::BlockSoundHandler& h) {
  for (auto& w : h.m_voices)
    if (auto v = w.lock()) {
      v->basevol = h.m_vm.MakeVolume(127, 0, h.m_cur_volume, h.m_cur_pan, v->g_vol, v->g_pan);
      v->SetVolume(h.m_vm.AdjustVolToGroup(v->basevol.left, h.m_group) >> 1, h.m_vm.AdjustVolToGroup(v->basevol.right, h.m_group) >> 1);
    }
  for (auto& c : h.m_children) refresh_volumes((snd::BlockSoundHandler&)*c);
}

// What RPC_Player does with one command, on OpenGOAL's functions.
static void game_command(const uint8_t* c) {
  int32_t id, a, b, d;
  SoundParams q;
  memcpy(&id, c + 4, 4);
  const int cmd = c[2] | c[3] << 8;
  auto params = [&](int at) { memcpy(&q, c + at, 29); };
  switch (cmd) {
    case 3: {
      int index = -1;
      for (unsigned i = 0; i < s_bank.sound_count && index < 0; ++i)
        if (!memcmp(s_bank.sound[i].name.data(), c + 16, 16)) index = (int)i;
      if (!id || index < 0) return;
      Sound* s = LookupSound(id);
      const bool again = s != nullptr;
      if (!s && !(s = AllocateSound(false))) return;
      params(32);
      memcpy(&s->params, &q, sizeof q);
      s->bank_entry = &s_bank.sound[index];
      s->is_music = 0;
      const u32 f = s->bank_entry->fallof_params;
      if (!(q.mask & 0x40)) s->params.fo_min = f & 0x3fff;
      if (!(q.mask & 0x80)) s->params.fo_max = f >> 14 & 0x3fff;
      if (!(q.mask & 0x100)) s->params.fo_curve = f >> 28;
      if (again) {
        UpdateVolume(s);
        game->SetSoundPmod(s->sound_handle, q.pitch_mod);
        return;
      }
      s->auto_time = 0;
      s->sound_handle = game->PlaySound(s_bank.bank_handle, index, GetVolume(s), GetPan(s), q.pitch_mod, q.bend);
      if (s->sound_handle) s->id = id;
    } break;
    case 4: if (Sound* s = LookupSound(id)) game->PauseSound(s->sound_handle); break;
    case 5: if (Sound* s = LookupSound(id)) game->StopSound(s->sound_handle); break;
    case 6: if (Sound* s = LookupSound(id)) game->ContinueSound(s->sound_handle); break;
    case 7:
      if (Sound* s = LookupSound(id)) {
        params(8);
        memcpy(&a, c + 40, 4);
        if (q.mask & 1) { if (q.mask & 0x10) { s->auto_time = a; s->new_volume = q.volume; } else s->params.volume = q.volume; }
        if (q.mask & 0x20) s->params.trans = q.trans;
        if (q.mask & 0x21) UpdateVolume(s);
        if (q.mask & 2) { s->params.pitch_mod = q.pitch_mod; game->SetSoundPmod(s->sound_handle, q.pitch_mod); }
      }
      break;
    case 8:
      memcpy(&a, c + 8, 4);
      for (int g = 0; g < 8; ++g) if ((c[4] >> g & 1) && g != 1 && g != 2) game->SetMasterVolume(g, a);
      for (auto& [k, u] : game->mHandlers) refresh_volumes((snd::BlockSoundHandler&)*u);
      break;
    case 9: game->PauseAllSoundsInGroup(c[4]); break;
    case 10: KillSoundsInGroup(c[4]); break;
    case 11: game->ContinueAllSoundsInGroup(c[4]); break;
    case 13: memcpy(&a, c + 4, 4); memcpy(&b, c + 8, 4); memcpy(&d, c + 12, 4); SetCurve(a, b, d); break;
    case 19: {
      Vec3w ear, cam;
      memcpy(&ear, c + 4, 12); memcpy(&cam, c + 16, 12); memcpy(&a, c + 28, 4);
      jak1::SetEarTrans(&ear, &ear, &cam, a);
    } break;
  }
}

// ---- comparing states
static std::string why;
#define DIFFERS(what, x, y) do { if ((x) != (y)) { why = fmt::format("{}: game {} port {}", what, x, y); return false; } } while (0)

static bool same_handler(const GkSfx& p, const GkSfxHandler& h, snd::BlockSoundHandler& g, bool paused_before) {
  DIFFERS("sound", (long)(g.m_sfx - &((snd::SFXBlock&)g.m_bank).Sounds[0]), (long)h.sfx);
  DIFFERS("done", (int)g.m_done, (int)h.done);
  DIFFERS("paused", (int)g.m_paused, (int)h.paused);
  if (!h.done) {
    DIFFERS("grain", (long)g.m_next_grain, (long)h.next);
    DIFFERS("wait", g.m_countdown, h.countdown);
  }
  DIFFERS("app volume", g.m_app_volume, h.app_volume);
  DIFFERS("volume", g.m_cur_volume, h.cur_volume);
  DIFFERS("pan", g.m_cur_pan, h.cur_pan);
  DIFFERS("pitch mod", g.m_cur_pm, h.cur_pm);
  DIFFERS("pitch bend", g.m_cur_pb, h.cur_pb);
  for (int i = 0; i < 4; ++i) DIFFERS("register", (int)g.m_registers[i], (int)h.reg[i]);
  // voices, newest first in the library's list
  std::vector<snd::BlockSoundVoice*> gv;
  for (auto& w : g.m_voices) if (auto v = w.lock()) if (!v->Dead()) gv.push_back(v.get());
  std::vector<const GkSfxVoice*> pv;
  for (auto& x : p.voices) if (x.v.on && x.owner == &h - p.handlers) pv.push_back(&x);
  std::sort(pv.begin(), pv.end(), [](auto* a, auto* b) { return a->v.serial > b->v.serial; });
  DIFFERS("voices", gv.size(), pv.size());
  for (size_t i = 0; i < gv.size(); ++i) {
    const auto& x = pv[i]->v;
    DIFFERS("envelope", (int)gv[i]->mADSR.Level(), (int)x.env.level);
    if (!paused_before && !h.paused && gv[i]->mPitch != x.pitch) { why = fmt::format("pitch: game {} port {}", gv[i]->mPitch, x.pitch); return false; }
    // volumes OpenGOAL zeroes on a killed voice and brings back: not compared
    if (!paused_before && !h.paused && pv[i]->g_vol) {
      DIFFERS("left", (int)gv[i]->mVolume.left.GetCurrent(), (int)x.vol_l);
      DIFFERS("right", (int)gv[i]->mVolume.right.GetCurrent(), (int)x.vol_r);
    }
  }
  int c = h.child;
  for (auto& u : g.m_children) {
    if (c < 0) { why = "a child the port lacks"; return false; }
    if (!same_handler(p, p.handlers[c], (snd::BlockSoundHandler&)*u, paused_before)) { why = "child " + why; return false; }
    c = p.handlers[c].sibling;
  }
  if (c >= 0) { why = "a child the game lacks"; return false; }
  return true;
}

static bool same_state(const GkSfx& p, bool paused_before) {
  DIFFERS("sounds running", game->mHandlers.size(), (size_t)p.order_count);
  unsigned i = 0;
  for (auto& [id, u] : game->mHandlers) {
    if (!same_handler(p, p.handlers[p.order[i]], (snd::BlockSoundHandler&)*u, paused_before)) { why = fmt::format("sound {}: {}", i, why); return false; }
    ++i;
  }
  for (int k = 0; k < 32; ++k) DIFFERS("shared register", (int)snd::g_block_reg[k], (int)p.block_reg[k]);
  for (int k = 0; k < 64; ++k) {
    DIFFERS("id", gSounds[k].id, p.sounds[k].id);
    if (gSounds[k].id) DIFFERS("asked volume", gSounds[k].params.volume, p.sounds[k].p.volume);
  }
  return true;
}

static void start_game(std::vector<uint8_t>& file, const GkSfxBank& b) {
  for (auto& s : gSounds) s = Sound{};
  sLastTick = 0;
  gEarTrans[0] = gCamTrans = Vec3w{};
  gCamAngle = 0;
  jak1::InitSound_Overlord();
  snd::g_block_reg.fill(0);
  size_t chunk = 0;
  for (size_t k = 2048; k + 56 < file.size(); k += 2048)
    if (!memcmp(&file[k + 24], "SBlk", 4) && file[k] == 3) { chunk = k; break; }
  s_bank.bank_handle = game->LoadBank(std::span<u8>(file).subspan(chunk));
  s_bank.sound_count = b.sbk.cue_count;
  s_bank.sound.resize(s_bank.sound_count);
  for (unsigned i = 0; i < s_bank.sound_count; ++i) memcpy((void*)&s_bank.sound[i], &file[24 + 20 * i], 20);
}

static void put32(uint8_t* p, int32_t v) { memcpy(p, &v, 4); }
static void put16(uint8_t* p, int v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
struct Command { uint8_t b[80]; };
static Command command(int cmd, int32_t id = 0) { Command c{}; put16(c.b + 2, cmd); put32(c.b + 4, id); return c; }
static Command ear(const int32_t e[3], const int32_t cam[3], int angle) {
  Command c = command(19);
  for (int i = 0; i < 3; ++i) { put32(c.b + 4 + 4 * i, e[i]); put32(c.b + 16 + 4 * i, cam[i]); }
  put32(c.b + 28, angle);
  return c;
}
static void fill_params(uint8_t* q, int mask, int pitch, int volume, const int32_t t[3], int group) {
  put16(q, mask); put16(q + 2, pitch); put32(q + 12, volume);
  for (int i = 0; i < 3; ++i) put32(q + 16 + 4 * i, t[i]);
  q[28] = (uint8_t)group;
}

static int random_runs(int count, unsigned first) {
  int bad = 0, full = 0, frames = 0, after_pause = 0;
  GkSfxStats sum{};
  static GkSfx port;
  for (unsigned seed = first; seed < first + (unsigned)count; ++seed) {
    srand(seed);
    static SbkMake m;
    mk_random(&m);
    size_t n;
    uint8_t* raw = mk_bank(&m, "test", &n);
    std::vector<uint8_t> file(raw, raw + n);
    GkSfxBank b;
    if (!gk_sfx_bank_open(&b, "test", raw, n)) { printf("seed %u: the port refused the bank\n", seed); return 1; }
    start_game(file, b);
    gk_sfx_init(&port);
    gk_sfx_bank_add(&port, &b);
    const bool pauses = seed % 4 == 0;  // see "known differences": after one, only up to the first change
    bool paused = false, ok = true, over = false;
    int next_id = 0x10000;
    int32_t e[3] = {0, 0, 0}, cam[3] = {0, 500, 3000};
    std::map<int, std::array<int32_t, 3>> at;
    static int16_t ga[1600];
    static int32_t pa[1600];
    int f = 0;
    for (; f < 240 && ok && !over; ++f) {
      std::vector<Command> list;
      const int todo = rand() % 3;
      for (int k = 0; k < todo; ++k) {
        const int what = rand() % 100, old = next_id > 0x10000 ? 0x10000 + rand() % (next_id - 0x10000) : 0x10000;
        std::array<int32_t, 3> t = {mk_pick(-20000, 20000), mk_pick(-4000, 4000), mk_pick(-20000, 20000)};
        if (what < 45 || (what < 60 && !at.count(old))) {
          const bool again = what >= 35 && at.count(old);
          const int id = again ? old : next_id++;
          Command c = command(3, id);
          memcpy(c.b + 16, m.name[(id * 7) % m.cues], 16);
          int mask = 0;
          if (rand() % 5 == 0) { mask |= 0x40; put16(c.b + 38, mk_pick(0, 20)); }
          if (rand() % 5 == 0) { mask |= 0x80; put16(c.b + 40, mk_pick(30, 300)); }
          fill_params(c.b + 32, mask, rand() % 3 ? 0 : mk_pick(-1500, 1500), mk_pick(200, 1024), t.data(), rand() % 5 ? 1 : 16);
          if (rand() % 6 == 0) { put16(c.b + 32, mask | 0x100); c.b[42] = (uint8_t)mk_pick(0, 7); }
          at[id] = t;
          list.push_back(c);
        } else if (what < 60) {
          Command c = command(7, old);
          const int mask = rand() & 0x23;
          fill_params(c.b + 8, mask, mk_pick(-1000, 1000), mk_pick(0, 1024), t.data(), 0);
          list.push_back(c);
        } else if (what < 68) {
          Command c = command(7, old);
          fill_params(c.b + 8, 0x11, 0, rand() & 1 ? -4 : mk_pick(0, 1024), t.data(), 0);
          put32(c.b + 40, mk_pick(1, 200));
          list.push_back(c);
        } else if (what < 82) list.push_back(command(5, old));
        else if (what < 86) {
          if (!pauses) continue;
          list.push_back(command(rand() & 1 ? 4 : 6, old)); paused = true; }
        else if (what < 90) {
          if (!pauses) continue;
          Command c = command(rand() & 1 ? 9 : 11); c.b[4] = (uint8_t)(rand() & 0x11); list.push_back(c); paused = true; }
        else if (what < 93) { Command c = command(10); c.b[4] = (uint8_t)(rand() & 1 ? 1 : 16); list.push_back(c); }
        else { Command c = command(8); c.b[4] = (uint8_t)(rand() & 0x11); put32(c.b + 8, mk_pick(-50, 1100)); list.push_back(c); }
      }
      for (int i = 0; i < 3; ++i) { e[i] += mk_pick(-300, 300); cam[i] += mk_pick(-300, 300); }
      list.push_back(ear(e, cam, rand() % 360));
      const unsigned mark = (unsigned)rand();
      const auto refused = port.stats.refused_limit;
      srand(mark);
      for (auto& c : list) gk_sfx_command(&port, c.b);
      memset(pa, 0, sizeof pa);
      gk_sfx_mix(&port, pa, 800);
      over = port.stats.refused_limit != refused || port.stats.voices_peak >= GK_SFX_VOICES || port.stats.refused_full || port.stats.runaway;
      if (over) { full++; break; }
      srand(mark);
      for (auto& c : list) game_command(c.b);
      s_cb((cubeb_stream*)&s_user, s_user, nullptr, ga, 800);
      ok = same_state(port, paused);
      if (!ok && paused) { ok = true; after_pause++; break; }
      srand(mark + 1);
    }
    frames += f;
    if (!ok) { printf("seed %u frame %d: %s\n", seed, f - 1, why.c_str()); ++bad; }
#define ADD(x) sum.x += port.stats.x
    ADD(plays); ADD(tones); ADD(bad_grains); ADD(unknown_grains); ADD(runaway); ADD(steals); ADD(refused_limit);
    free(port.banks[0].file);
    port.banks[0] = GkSfxBank{};
  }
  printf("%d banks, %d frames, %u sounds, %u tones: %d differ (%d ended early at a voice or instance limit, %d after a pause)\n", count, frames,
         sum.plays, sum.tones, bad, full, after_pause);
  if (sum.bad_grains || sum.unknown_grains) printf("bad grains %u, unknown %u\n", sum.bad_grains, sum.unknown_grains);
  return bad != 0;
}

// Falloff and panning on their own, over the whole range.
static int numbers() {
  static GkSfx p;
  gk_sfx_init(&p);
  jak1::InitSound_Overlord();
  int bad = 0, off = 0, bad_angle = 0;
  srand(7);
  for (int i = 0; i < 400000; ++i) {
    const int reach = i % 3 == 0 ? 3000 : i % 3 == 1 ? 40000 : 400000;
    Vec3w t{mk_pick(-reach, reach), mk_pick(-reach, reach), mk_pick(-reach, reach)}, c{mk_pick(-reach, reach), 0, mk_pick(-reach, reach)};
    gEarTrans[0] = {0, 0, 0}; gCamTrans = c; gCamAngle = rand() % 360;
    memcpy(p.cam, &c, 12); p.cam_angle = gCamAngle;
    const int curve = rand() % 8, lo = mk_pick(0, 100), hi = mk_pick(lo, 1000), v = mk_pick(0, 1024);
    const int g = CalculateFalloffVolume(&t, v, curve, lo, hi), q = gk_sfx_falloff(&p, &t.x, v, curve, lo, hi);
    if (g != q && ++bad <= 5) printf("[%d %d %d] falloff curve %d %d..%d vol %d: game %d port %d\n", t.x, t.y, t.z, curve, lo, hi, v, g, q);
    if (abs(g - q) == 1) off++;
    const int ag = CalculateAngle(&t), aq = gk_sfx_angle(&p, &t.x);
    if (ag != aq && ++bad_angle <= 5) printf("angle: game %d port %d\n", ag, aq);
  }
  printf("falloff: %d of 400000 differ (%d by 1), angle: %d differ\n", bad, off, bad_angle);
  return bad || bad_angle;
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

static int bank_file(const char* path, unsigned seconds, const char* prefix) {
  FILE* f = fopen(path, "rb");
  if (!f) { perror(path); return 2; }
  std::vector<uint8_t> file;
  uint8_t tmp[65536];
  for (size_t n; (n = fread(tmp, 1, sizeof tmp, f)) > 0;) file.insert(file.end(), tmp, tmp + n);
  fclose(f);
  const char* base = strrchr(path, '/');
  base = base ? base + 1 : path;
  static GkSfx port;
  std::vector<int16_t> wa, wb;
  int bad = 0, silent = 0;
  unsigned types[64] = {0}, cues = 0;
  GkSfxStats sum{};
  for (unsigned cue = 0;; ++cue) {
    std::vector<uint8_t> mine = file;
    GkSfxBank b;
    if (!gk_sfx_bank_open(&b, "bank", mine.data(), mine.size())) { printf("%-14s REFUSED by the port\n", base); return 1; }
    cues = b.sbk.cue_count;
    if (cue >= cues) break;
    if (!cue)
      for (unsigned g = 0; g < b.sbk.tone_count; ++g) { const uint8_t t = mine[b.sbk.tone_table + 40 * g]; types[t < 63 ? t : 63]++; }
    start_game(file, b);
    gk_sfx_init(&port);
    gk_sfx_bank_add(&port, &b);
    std::vector<int16_t> a, p;
    const int32_t zero[3] = {0, 0, 0};
    std::string name((const char*)&file[24 + 20 * cue], strnlen((const char*)&file[24 + 20 * cue], 16));
    bool ok = true;
    const unsigned frames = seconds * 60;
    unsigned first_diff = 0;
    for (unsigned v = 0; v < frames; ++v) {
      std::vector<Command> list;
      const double turn = v * 0.02;
      const int32_t t[3] = {(int32_t)(1500 * sin(turn)), 0, (int32_t)(1500 * cos(turn))};
      if (v == 0 || (v < frames / 2 && port.sounds[0].id)) {
        Command c = command(3, 0x10000);
        memcpy(c.b + 16, &file[24 + 20 * cue], 16);
        fill_params(c.b + 32, 0, 0, 1024, t, 1);
        list.push_back(c);
      }
      if (v == frames / 2) list.push_back(command(5, 0x10000));
      list.push_back(ear(zero, zero, 0));
      srand(v + 1);
      for (auto& c : list) gk_sfx_command(&port, c.b);
      int32_t acc[1600] = {0};
      gk_sfx_mix(&port, acc, 800);
      p.resize(p.size() + 1600);
      gk_mus_clip(&p[p.size() - 1600], acc, 800);
      srand(v + 1);
      a.resize(a.size() + 1600);
      try {
        for (auto& c : list) game_command(c.b);
        s_cb((cubeb_stream*)&s_user, s_user, nullptr, &a[a.size() - 1600], 800);
      } catch (std::exception& x) { why = std::string("OpenGOAL's player stopped: ") + x.what(); ok = false; first_diff = v; break; }
      if (ok && !same_state(port, false)) { ok = false; first_diff = v; }
    }
    for (auto& x : a) x = (int16_t)std::max(-32768, std::min(32767, 2 * x));  // its synth halves the mix
    double ea = 0, eb = 0;
    for (size_t i = 0; i < a.size(); ++i) { ea += (double)a[i] * a[i]; eb += (double)p[i] * p[i]; }
    const double db = ea > 0 && eb > 0 ? 10 * log10(eb / ea) : ea == eb ? 0 : 99;
    if (!ok || fabs(db) > 1) { printf("%-14s %-16s DIFF %+.2f dB frame %u %s\n", base, name.c_str(), db, first_diff, ok ? "" : why.c_str()); ++bad; }
    if (ea == 0 && eb == 0) ++silent;
    ADD(noise); ADD(reverb_only); ADD(plugins); ADD(indirect); ADD(unknown_grains); ADD(runaway); ADD(bad_grains); ADD(steals); ADD(decode_errors);
    if (prefix) { wa.insert(wa.end(), a.begin(), a.end()); wb.insert(wb.end(), p.begin(), p.end()); }
  }
  if (prefix) { wav(std::string(prefix) + "-game.wav", wa); wav(std::string(prefix) + "-port.wav", wb); }
  printf("%-14s %s: %u sounds, %d differ, %d silent in both; grains", base, bad ? "DIFF" : "ok", cues, bad, silent);
  for (int i = 0; i < 64; ++i) if (types[i]) printf(" %d:%u", i, types[i]);
  printf("; noise %u reverb_only %u plugin %u other_bank %u unknown %u runaway %u bad %u steals %u decode %u\n", sum.noise,
         sum.reverb_only, sum.plugins, sum.indirect, sum.unknown_grains, sum.runaway, sum.bad_grains, sum.steals, sum.decode_errors);
  return bad != 0;
}

int main(int argc, char** argv) {
  if (argc > 2 && !strcmp(argv[1], "--random"))
    return numbers() | random_runs(atoi(argv[2]), argc > 3 ? (unsigned)atoi(argv[3]) : 1);
  if (argc < 2) { fprintf(stderr, "usage: sfx_compare --random COUNT [SEED] | FILE.SBK [seconds] [WAV prefix]\n"); return 2; }
  return bank_file(argv[1], argc > 2 ? (unsigned)atoi(argv[2]) : 4, argc > 3 ? argv[3] : nullptr);
}
