// fr3_to_bg3: convert one OpenGOAL level file (.fr3) into the New 3DS
// background format (.bg3, see bg3_format.h).
//
// Input is what OpenGOAL's own decompiler writes for every level when it
// extracts levels from the owner's disc. This tool only changes layout for
// the PICA: it does not invent, simplify or re-author any geometry.
//
// Usage: fr3_to_bg3 in.fr3 out.bg3 [--report] [--texture-bytes N] [--texture-psnr DB]
//        fr3_to_bg3 in.fr3 --sizes
//        fr3_to_bg3 --self-test
//
// Build: see build.sh in this directory (needs a jak-project checkout at the
// commit pinned in tools/opengoal/UPSTREAM_COMMIT).

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <stdexcept>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

#include "etc1.h"
#include "tie_lod.h"

extern "C" {
#include "bg3_runtime.h"
}

static_assert(sizeof(Bg3Header) == 96, "header layout");
static_assert(sizeof(Bg3Texture) == 20, "texture layout");
static_assert(sizeof(Bg3Vertex) == 16, "vertex layout");
static_assert(sizeof(Bg3Segment) == 28, "segment layout");
static_assert(sizeof(Bg3EnvVertex) == 12, "envmap vertex layout");
static_assert(sizeof(Bg3Draw) == 28, "draw layout");
static_assert(sizeof(Bg3Group) == 8, "group layout");
static_assert(sizeof(Bg3Node) == 24, "node layout");
static_assert(sizeof(Bg3Tree) == 72, "tree layout");
static_assert(sizeof(Bg3MercVertex) == 32, "merc vertex layout");
static_assert(sizeof(Bg3MercBatch) == 28, "merc batch layout");
static_assert(sizeof(Bg3MercDraw) == 20, "merc draw layout");
static_assert(sizeof(Bg3MercEffect) == 80, "merc effect layout");
static_assert(sizeof(Bg3MercModel) == 128, "merc model layout");
static_assert(sizeof(Bg3WindInstance) == 72, "wind instance layout");
static_assert(sizeof(Bg3WindGroup) == 16, "wind group layout");
static_assert(sizeof(Bg3WindDraw) == 16, "wind draw layout");
static_assert(sizeof(Bg3WindTree) == 72, "wind tree layout");
static_assert(sizeof(Bg3TieInstance) == 24, "tie instance layout");
static_assert(sizeof(Bg3TieProto) == 28, "tie prototype layout");
static_assert(sizeof(Bg3TieLod) == 16, "tie lod layout");

// The most the level's textures may take together (--texture-bytes), all mip
// levels. Without it every texture keeps the game's own texels.
uint64_t g_texture_bytes = UINT64_MAX;
uint32_t g_chunk_bytes = BG3_CHUNK_BYTES;  // the self-test uses small ones
TieLodSide g_tie_lod;

static uint32_t tlod_u32(const std::vector<uint8_t>& b, size_t* at) {
  if (*at + 4 > b.size()) throw std::runtime_error(".tlod ends early");
  uint32_t v;
  memcpy(&v, b.data() + *at, 4);
  *at += 4;
  return v;
}
static float tlod_f32(const std::vector<uint8_t>& b, size_t* at) {
  const uint32_t u = tlod_u32(b, at);
  float f;
  memcpy(&f, &u, 4);
  return f;
}

TieLodSide parse_tie_lod(const std::vector<uint8_t>& b) {
  if (b.size() < 8 || memcmp(b.data(), "TLOD", 4)) throw std::runtime_error("not a .tlod file");
  size_t at = 4;
  if (tlod_u32(b, &at) != 1) throw std::runtime_error(".tlod version");
  TieLodSide side;
  while (at < b.size()) {
    if (tlod_u32(b, &at) != 0x45455254u) throw std::runtime_error(".tlod record");
    const int geo = (int)tlod_u32(b, &at);
    const uint32_t index = tlod_u32(b, &at);
    if (geo < 0 || geo >= tfrag3::TIE_GEOS) throw std::runtime_error(".tlod geom");
    TieLodTree t;
    const uint32_t np = tlod_u32(b, &at);
    if (np > b.size()) throw std::runtime_error(".tlod prototypes");
    for (uint32_t i = 0; i < np; i++) {
      TieLodProto p;
      p.flags = tlod_u32(b, &at);
      for (float& d : p.dists) d = tlod_f32(b, &at);
      p.envmap_rfade = tlod_f32(b, &at);
      p.envmap_fade_far = tlod_f32(b, &at);
      t.protos.push_back(p);
    }
    const uint32_t ni = tlod_u32(b, &at);
    if (ni > b.size()) throw std::runtime_error(".tlod instances");
    for (uint32_t i = 0; i < ni; i++) {
      TieLodInstance in;
      const uint32_t w = tlod_u32(b, &at);
      in.id = (uint16_t)w;
      in.proto = (uint16_t)(w >> 16);
      for (float& c : in.sphere) c = tlod_f32(b, &at);
      t.instances.push_back(in);
    }
    const uint32_t nd = tlod_u32(b, &at);
    if (nd > b.size()) throw std::runtime_error(".tlod draws");
    for (uint32_t i = 0; i < nd; i++) {
      const uint32_t ng = tlod_u32(b, &at);
      if (ng > b.size()) throw std::runtime_error(".tlod groups");
      std::vector<TieLodGroup> gs;
      for (uint32_t k = 0; k < ng; k++) {
        TieLodGroup g;
        const uint32_t w = tlod_u32(b, &at);
        g.id = (uint16_t)w;
        g.proto = (uint16_t)(w >> 16);
        g.num_tris = tlod_u32(b, &at);
        g.num_inds = tlod_u32(b, &at);
        gs.push_back(g);
      }
      t.draws.push_back(std::move(gs));
    }
    if (!side.emplace(std::make_pair(geo, index), std::move(t)).second)
      throw std::runtime_error(".tlod has a tree twice");
  }
  return side;
}

std::vector<uint8_t> write_tie_lod(const TieLodSide& side) {
  std::vector<uint8_t> o;
  auto u = [&](uint32_t v) { o.insert(o.end(), (uint8_t*)&v, (uint8_t*)&v + 4); };
  auto f = [&](float v) { o.insert(o.end(), (uint8_t*)&v, (uint8_t*)&v + 4); };
  o.insert(o.end(), {'T', 'L', 'O', 'D'});
  u(1);
  for (const auto& [key, t] : side) {
    u(0x45455254u);
    u((uint32_t)key.first);
    u(key.second);
    u((uint32_t)t.protos.size());
    for (const auto& p : t.protos) {
      u(p.flags);
      for (float d : p.dists) f(d);
      f(p.envmap_rfade);
      f(p.envmap_fade_far);
    }
    u((uint32_t)t.instances.size());
    for (const auto& in : t.instances) {
      u(in.id | (uint32_t)in.proto << 16);
      for (float c : in.sphere) f(c);
    }
    u((uint32_t)t.draws.size());
    for (const auto& d : t.draws) {
      u((uint32_t)d.size());
      for (const auto& g : d) {
        u(g.id | (uint32_t)g.proto << 16);
        u(g.num_tris);
        u(g.num_inds);
      }
    }
  }
  return o;
}

namespace {

[[noreturn]] void fail(const std::string& why) {
  throw std::runtime_error(why);
}

struct Out {
  std::vector<uint8_t> b;
  std::vector<uint32_t> chunks{0};  // where each starts
  uint32_t pos() const { return (uint32_t)b.size(); }
  void align(uint32_t a) {
    while (b.size() % a) b.push_back(0);
  }
  void cut() {
    align(128);
    if (pos() > chunks.back()) chunks.push_back(pos());
  }
  // one item, which stays in one chunk
  uint32_t put(const void* p, size_t n, uint32_t a = 4) {
    align(a);
    if (pos() > chunks.back() && pos() - chunks.back() + n > g_chunk_bytes) cut();
    uint32_t at = pos();
    const uint8_t* q = (const uint8_t*)p;
    b.insert(b.end(), q, q + n);
    return at;
  }
  template <typename T>
  uint32_t put_vec(const std::vector<T>& v, uint32_t a = 4) {
    return put(v.data(), v.size() * sizeof(T), a);
  }
  // Tables that several trees of a level share (a detail level's visibility
  // nodes, the time-of-day colours of one source tree's categories): kept once.
  std::map<std::string, uint32_t> shared;
  template <typename T>
  uint32_t put_shared(const std::vector<T>& v) {
    std::string bytes((const char*)v.data(), v.size() * sizeof(T));
    auto it = shared.find(bytes);
    if (it == shared.end()) it = shared.emplace(std::move(bytes), put_vec(v, 16)).first;
    return it->second;
  }
  template <typename T>
  void patch(uint32_t at, const T& v) {
    if (at + sizeof(T) > b.size()) fail("patch out of range");
    memcpy(b.data() + at, &v, sizeof(T));
  }
};

// ---- textures -------------------------------------------------------------

// Byte offset of texel (x,y) in a PICA 8x8 Morton-tiled RGBA8 image of width w.
uint32_t pica_texel(uint32_t x, uint32_t y, uint32_t w) {
  uint32_t k = ((y / 8) * (w / 8) + x / 8) * 64;
  for (uint32_t j = 0; j < 3; j++)
    k += (((x >> j) & 1) + 2 * ((y >> j) & 1)) << (2 * j);
  return 4 * k;
}

bool pow2(uint32_t v) {
  return v && !(v & (v - 1));
}

// Number of extra mip levels citro3d allows for w x h (smallest side >= 8).
int mip_levels(uint32_t w, uint32_t h) {
  int n = 0;
  while (w > 8 && h > 8) {
    w /= 2;
    h /= 2;
    n++;
  }
  return n;
}

struct Rgba {
  uint8_t r, g, b, a;
};

using Image = std::vector<Rgba>;

// One tfrag3 texture (RGBA8, red in the low byte, PS2 alpha scale) and its
// smaller levels, rows in the game's order. Smaller levels average 2x2
// texels; colour is weighted by alpha so clear texels can't tint cutout
// edges. Images smaller than 8 in a dimension are repeated up to 8, which
// samples identically under repeat wrapping.
std::vector<Image> mip_chain(const tfrag3::Texture& t, uint32_t* w_out, uint32_t* h_out, bool* alpha_out) {
  uint32_t w = t.w, h = t.h;
  if (!pow2(w) || !pow2(h) || w > 1024 || h > 1024)
    fail("texture " + t.debug_name + " is not a power of two up to 1024");
  if (t.data.size() != (size_t)w * h) fail("texture " + t.debug_name + " has the wrong size");
  uint32_t W = std::max(w, 8u), H = std::max(h, 8u);
  Image img(W * H);
  bool alpha = false;
  for (uint32_t y = 0; y < H; y++)
    for (uint32_t x = 0; x < W; x++) {
      uint32_t p = t.data[(y % h) * w + (x % w)];
      Rgba c{(uint8_t)p, (uint8_t)(p >> 8), (uint8_t)(p >> 16), (uint8_t)(p >> 24)};
      if (c.a < 0x80) alpha = true;
      img[y * W + x] = c;
    }
  int levels = mip_levels(W, H);
  std::vector<Image> out;
  uint32_t lw = W, lh = H;
  for (int l = 0;; l++) {
    out.push_back(img);
    if (l == levels) break;
    uint32_t nw = lw / 2, nh = lh / 2;
    Image next(nw * nh);
    for (uint32_t y = 0; y < nh; y++)
      for (uint32_t x = 0; x < nw; x++) {
        uint32_t asum = 0, wsum[3] = {0, 0, 0}, psum[3] = {0, 0, 0};
        for (uint32_t k = 0; k < 4; k++) {
          const Rgba& c = img[(2 * y + (k >> 1)) * lw + 2 * x + (k & 1)];
          asum += c.a;
          const uint8_t ch[3] = {c.r, c.g, c.b};
          for (int i = 0; i < 3; i++) {
            wsum[i] += c.a * ch[i];
            psum[i] += ch[i];
          }
        }
        Rgba o;
        uint8_t* oc[3] = {&o.r, &o.g, &o.b};
        for (int i = 0; i < 3; i++)
          *oc[i] = (uint8_t)(asum ? (wsum[i] + asum / 2) / asum : (psum[i] + 2) / 4);
        o.a = (uint8_t)((asum + 2) / 4);
        next[y * nw + x] = o;
      }
    img.swap(next);
    lw = nw;
    lh = nh;
  }
  *w_out = W;
  *h_out = H;
  *alpha_out = alpha;
  return out;
}

// What the level's draws do with a texture, which decides how it may be
// compressed.
struct TexUse {
  bool tree = false;    // ground, scenery or grass draws, first pass
  bool merc = false;    // a character or object draw
  bool blend = false;   // a blended ground draw: graded alpha keeps 8 bits
  bool exact = false;   // a draw that shows the texture's alpha exactly and
                        // has no place to correct it: the shiny second pass,
                        // the pass under it (its alpha is the shine's mask)
                        // and blended merc draws
};

std::vector<TexUse> texture_uses(const tfrag3::Level& lev, int tie_geos) {
  std::vector<TexUse> use(lev.textures.size());
  auto at = [&](int64_t i) -> TexUse* { return i >= 0 && (size_t)i < use.size() ? &use[i] : nullptr; };
  auto tree = [](TexUse* u, DrawMode mode) {
    u->tree = true;
    if (mode.get_ab_enable()) u->blend = true;
  };
  for (const auto& geo : lev.tfrag_trees)
    for (const auto& t : geo)
      for (const auto& d : t.draws)
        if (auto* u = at(d.tree_tex_id)) tree(u, d.mode);
  for (int g = 0; g < tie_geos; g++)
    for (const auto& t : lev.tie_trees[g]) {
      for (int c = 0; c < tfrag3::kNumTieCategories; c++)
        for (size_t i = t.category_draw_indices[c]; i < t.category_draw_indices[c + 1]; i++)
          if (auto* u = at(t.static_draws.at(i).tree_tex_id)) {
            tree(u, t.static_draws[i].mode);
            if (c >= 3) u->exact = true;  // the envmap categories, both passes
          }
      for (const auto& d : t.instanced_wind_draws)
        if (auto* u = at(d.tree_tex_id)) tree(u, d.mode);
    }
  for (const auto& t : lev.shrub_trees)
    for (const auto& d : t.static_draws)
      if (auto* u = at(d.tree_tex_id)) tree(u, d.mode);
  auto merc = [&](const std::vector<tfrag3::MercDraw>& draws, bool envmap) {
    for (const auto& d : draws)
      if (auto* u = at(d.tree_tex_id)) {
        u->merc = true;
        if (envmap || d.mode.get_ab_enable()) u->exact = true;
      }
  };
  for (const auto& m : lev.merc_data.models)
    for (const auto& e : m.effects) {
      merc(e.all_draws, e.has_envmap);
      merc(e.mod.fix_draw, e.has_envmap);
      merc(e.mod.mod_draw, e.has_envmap);
      if (e.has_envmap)
        if (auto* u = at(e.envmap_texture)) u->merc = u->exact = true;
    }
  return use;
}

// Lowest peak signal-to-noise ratio (dB, over the texels that show) a
// compressed texture may have, whatever the budget (--texture-psnr).
double g_texture_psnr = 31.0;

double psnr(double err, double texels) {
  return err <= 0.0 || texels <= 0.0 ? 100.0 : 10.0 * std::log10(255.0 * 255.0 * 3.0 * texels / err);
}

// One way to store a texture. db 100: the game's own texels.
struct TexOption {
  uint8_t fmt, alpha_max;
  double db;
  std::vector<uint8_t> data;
};
struct TexChoices {
  Bg3Texture tex{};
  std::vector<TexOption> way;  // largest (the original) first
  size_t pick = 0;
};

// Lays one texture out for the PICA, in every form it may take. Memory rows
// run bottom-up: the PICA samples row m at t = 1 - (m + 0.5) / h (Azahar's
// sw_rasterizer inverts t the same way). PS2 and OpenGOAL put image row 0 at
// t = 0, so rows are stored flipped and the game's own texture coordinates
// are used unchanged.
TexChoices texture_choices(const tfrag3::Texture& t, const TexUse& use, bool compress) {
  TexChoices made;
  uint32_t W, H;
  bool alpha = false;
  auto chain = mip_chain(t, &W, &H, &alpha);
  made.tex.w = (uint16_t)W;
  made.tex.h = (uint16_t)H;
  made.tex.levels = (uint8_t)(chain.size() - 1);
  made.tex.has_alpha = alpha;

  auto levels = [&](auto&& each) {
    for (size_t l = 0; l < chain.size(); l++) each(chain[l], W >> l, H >> l);
  };
  uint8_t amin = 255, amax = 0;
  for (const auto& img : chain)
    for (const auto& c : img) {
      amin = std::min(amin, c.a);
      amax = std::max(amax, c.a);
    }
  // no alpha to store when every texel has the same one and the draws that
  // use it can apply it (see bg3_format.h)
  const bool ground = use.tree && !use.merc && !use.exact && amax > 0;
  const bool flat = amin == amax && ground;

  // the game's own texels
  TexOption own{(uint8_t)(flat ? BG3_TEX_RGB8 : BG3_TEX_RGBA8), flat ? amax : (uint8_t)255, 100.0, {}};
  levels([&](const Image& img, uint32_t w, uint32_t h) {
    const size_t base = own.data.size(), each = flat ? 3 : 4;
    own.data.resize(base + (size_t)w * h * each);
    for (uint32_t y = 0; y < h; y++)
      for (uint32_t x = 0; x < w; x++) {
        const Rgba& c = img[(h - 1 - y) * w + x];
        uint8_t* q = own.data.data() + base + pica_texel(x, y, w) / 4 * each;
        if (!flat) *q++ = c.a;  // PICA byte order: A, B, G, R
        q[0] = c.b;
        q[1] = c.g;
        q[2] = c.r;
      }
  });
  made.way.push_back(std::move(own));

  // A soft edge or glow that is blended would show steps in 4 bits; a cutout
  // (nearly every texel clear or full) does not.
  size_t between = 0;
  for (const auto& c : chain[0]) between += c.a > amax / 16 && c.a < amax - amax / 16;
  const bool graded = between * 10 > chain[0].size() && amin != amax;
  if (!compress || !(use.tree || use.merc) || use.exact || (use.blend && graded) || !amax) return made;
  const uint8_t amax_out = use.merc ? 255 : amax;

  if (flat) {
    TexOption o{BG3_TEX_RGB565, amax_out, 0.0, {}};
    double err = 0, seen = 0;
    levels([&](const Image& img, uint32_t w, uint32_t h) {
      const size_t base = o.data.size();
      o.data.resize(base + (size_t)w * h * 2);
      for (uint32_t y = 0; y < h; y++)
        for (uint32_t x = 0; x < w; x++) {
          const Rgba& c = img[(h - 1 - y) * w + x];
          const int r = (c.r * 31 + 127) / 255, g = (c.g * 63 + 127) / 255, b = (c.b * 31 + 127) / 255;
          const int d[3] = {(r << 3 | r >> 2) - c.r, (g << 2 | g >> 4) - c.g, (b << 3 | b >> 2) - c.b};
          err += d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
          seen += 1;
          const uint16_t v = (uint16_t)(r << 11 | g << 5 | b);
          memcpy(o.data.data() + base + pica_texel(x, y, w) / 2, &v, 2);
        }
    });
    o.db = psnr(err, seen);
    if (o.db >= g_texture_psnr) made.way.push_back(std::move(o));
  }
  {
    TexOption o{(uint8_t)(flat ? BG3_TEX_ETC1 : BG3_TEX_ETC1A4), amax_out, 0.0, {}};
    double err = 0, seen = 0;
    levels([&](const Image& img, uint32_t w, uint32_t h) {
      for (uint32_t ty = 0; ty < h; ty += 8)
        for (uint32_t tx = 0; tx < w; tx += 8)
          for (uint32_t sub = 0; sub < 4; sub++) {
            uint8_t px[16][3], weight[16];
            uint64_t a4 = 0;
            for (uint32_t x = 0; x < 4; x++)
              for (uint32_t y = 0; y < 4; y++) {
                const Rgba& c = img[(h - 1 - (ty + 4 * (sub >> 1) + y)) * w + tx + 4 * (sub & 1) + x];
                const uint32_t n = 4 * x + y;
                px[n][0] = c.r;
                px[n][1] = c.g;
                px[n][2] = c.b;
                weight[n] = c.a != 0;
                seen += weight[n];
                const uint32_t top = amax_out;
                a4 |= (uint64_t)std::min(15u, (c.a * 15u + top / 2) / top) << (4 * n);
              }
            uint64_t block;
            err += etc1::encode(px, weight, &block);
            const size_t at = o.data.size();
            o.data.resize(at + (flat ? 8 : 16));
            if (!flat) memcpy(o.data.data() + at, &a4, 8);
            memcpy(o.data.data() + at + (flat ? 0 : 8), &block, 8);
          }
    });
    o.db = psnr(err, seen);
    // a larger form that is no closer to the original is never worth it
    while (made.way.size() > 1 && made.way.back().db <= o.db) made.way.pop_back();
    if (o.db >= g_texture_psnr) made.way.push_back(std::move(o));
  }
  return made;
}

// Picks a form for every texture so that together they take no more than
// limit, with the worst of them as close to the original as possible: the
// highest dB line T for which "the smallest form at T dB or better" fits.
// What is left over then goes to the textures that lost the most.
uint64_t pick_textures(std::vector<TexChoices>& all, uint64_t limit) {
  auto bytes = [](const TexOption& o) { return (uint64_t)((o.data.size() + 127) & ~(size_t)127); };
  auto at_line = [&](double line, bool set) {
    uint64_t sum = 0;
    for (auto& t : all) {
      size_t p = 0;
      for (size_t k = 1; k < t.way.size(); k++)
        if (t.way[k].db >= line) p = k;
      if (set) t.pick = p;
      sum += bytes(t.way[p]);
    }
    return sum;
  };
  std::vector<double> lines{100.5, 0.0};
  for (const auto& t : all)
    for (size_t k = 1; k < t.way.size(); k++) lines.push_back(t.way[k].db);
  std::sort(lines.begin(), lines.end(), std::greater<>());
  size_t lo = 0, hi = lines.size() - 1;  // the first line that fits, or the last
  while (lo < hi) {
    const size_t mid = (lo + hi) / 2;
    if (at_line(lines[mid], false) <= limit) hi = mid;
    else lo = mid + 1;
  }
  uint64_t sum = at_line(lines[lo], true);
  std::vector<TexChoices*> worst;
  for (auto& t : all)
    if (t.pick) worst.push_back(&t);
  std::sort(worst.begin(), worst.end(),
            [](auto* a, auto* b) { return a->way[a->pick].db < b->way[b->pick].db; });
  for (auto* t : worst)
    for (size_t k = 0; k < t->pick; k++) {
      const uint64_t more = bytes(t->way[k]) - bytes(t->way[t->pick]);
      if (sum + more > limit) continue;
      sum += more;
      t->pick = k;
    }
  return sum;
}

// What became of the textures, by what they are on, and each changed one.
void report_textures(const tfrag3::Level& lev, const std::vector<TexUse>& uses,
                     const std::vector<TexChoices>& all, uint64_t sum) {
  static const char* const fmt[BG3_TEX_FORMATS] = {"rgba8", "etc1", "etc1a4", "rgb565", "rgb8"};
  static const char* const group[4] = {"ground and scenery", "characters and objects", "both", "no draw"};
  struct {
    uint32_t n = 0, changed = 0;
    uint64_t own = 0, now = 0;
    double worst = 100, total = 0;
  } g[4];
  for (size_t i = 0; i < all.size(); i++) {
    const auto& o = all[i].way[all[i].pick];
    const uint32_t texels = (uint32_t)(all[i].way[0].data.size() * 8 / bg3_tex_bits(all[i].way[0].fmt));
    auto& a = g[uses[i].tree ? (uses[i].merc ? 2 : 0) : uses[i].merc ? 1 : 3];
    a.n++;
    a.own += texels * 4ull;
    a.now += o.data.size();
    if (!all[i].pick) continue;
    a.changed++;
    a.worst = std::min(a.worst, o.db);
    a.total += o.db;
    printf("texture changed: %s/%s %ux%u %s %.1f dB, %zu bytes instead of %u\n",
           lev.textures[i].debug_tpage_name.c_str(), lev.textures[i].debug_name.c_str(), all[i].tex.w,
           all[i].tex.h, fmt[o.fmt], o.db, o.data.size(), texels * 4);
  }
  for (int k = 0; k < 4; k++)
    if (g[k].n)
      printf("textures on %s: %u, of which %u changed; %llu bytes instead of %llu; changed ones worst %.1f dB, "
             "mean %.1f dB\n",
             group[k], g[k].n, g[k].changed, (unsigned long long)g[k].now, (unsigned long long)g[k].own,
             g[k].worst, g[k].changed ? g[k].total / g[k].changed : 100.0);
  if (g_texture_bytes == UINT64_MAX)
    printf("textures total: %llu bytes, no limit, all the game's own texels\n", (unsigned long long)sum);
  else
    printf("textures total: %llu bytes, limit %llu%s\n", (unsigned long long)sum,
           (unsigned long long)g_texture_bytes,
           sum > g_texture_bytes ? ": OVER, and nothing more may be compressed" : "");
}

// ---- tfrag trees ----------------------------------------------------------

struct Tri {
  uint32_t v[3];
};

// The draw's full index stream, in the same order OpenGOAL unpacks it:
// every run as a strip (with a restart after it when the tree uses strips),
// then the plain indices.
std::vector<uint32_t> draw_stream(const tfrag3::StripDraw& d, bool strips) {
  std::vector<uint32_t> s;
  for (auto& run : d.runs) {
    for (uint32_t i = 0; i < run.length; i++) s.push_back(run.vertex0 + i);
    if (strips) s.push_back(UINT32_MAX);
  }
  s.insert(s.end(), d.plain_indices.begin(), d.plain_indices.end());
  return s;
}

// Triangles of one visibility group's slice [a, b) of the stream.
void group_triangles(const std::vector<uint32_t>& s, size_t a, size_t b, bool strips,
                     std::vector<Tri>& out) {
  if (!strips) {
    if ((b - a) % 3) fail("triangle list group is not a multiple of 3");
    for (size_t i = a; i < b; i += 3) out.push_back({{s[i], s[i + 1], s[i + 2]}});
    return;
  }
  size_t i = a;
  while (i < b) {
    size_t j = i;
    while (j < b && s[j] != UINT32_MAX) j++;
    // strip s[i..j)
    for (size_t k = i; k + 2 < j; k++) {
      uint32_t p = s[k], q = s[k + 1], r = s[k + 2];
      if (p == q || q == r || p == r) continue;  // degenerate join
      if ((k - i) & 1)
        out.push_back({{q, p, r}});
      else
        out.push_back({{p, q, r}});
    }
    i = j + 1;
  }
}

// Triangles, in their order and with their winding, as strips: each triangle
// either goes on from the last two vertices of the strip before it or starts a
// new one. (The source's own strips come back out, and lists get some too.)
std::vector<std::vector<uint32_t>> strips_of(const std::vector<Tri>& tris) {
  std::vector<std::vector<uint32_t>> out;
  // the vertex t adds after a strip that ends in p, q; odd: its place in the strip
  auto next = [](const Tri& t, uint32_t p, uint32_t q, bool odd, uint32_t* r) {
    if (odd) std::swap(p, q);
    for (int k = 0; k < 3; k++)
      if (t.v[k] == p && t.v[(k + 1) % 3] == q) {
        *r = t.v[(k + 2) % 3];
        return true;
      }
    return false;
  };
  for (size_t i = 0; i < tris.size(); i++) {
    uint32_t r;
    if (!out.empty()) {
      auto& s = out.back();
      if (next(tris[i], s[s.size() - 2], s.back(), s.size() % 2, &r)) {
        s.push_back(r);
        continue;
      }
    }
    const uint32_t* v = tris[i].v;
    int turn = 0;  // start where the next triangle can go on
    for (int k = 0; i + 1 < tris.size() && k < 3; k++)
      if (next(tris[i + 1], v[(k + 1) % 3], v[(k + 2) % 3], true, &r)) {
        turn = k;
        break;
      }
    out.push_back({v[turn], v[(turn + 1) % 3], v[(turn + 2) % 3]});
  }
  return out;
}

struct TreeStats {
  uint32_t tris = 0, verts_out = 0, segments = 0, anim_draws = 0, indices = 0;
  int st_shift = 0;
  double st_max_err = 0;  // largest texture-coordinate rounding error
};

// What write_tree needs from either kind of tree.
struct TreeInput {
  uint8_t kind = 0, geo = 0;
  bool use_strips = true;
  const std::vector<tfrag3::PreloadedVertex>* verts = nullptr;  // unpacked
  const std::vector<tfrag3::StripDraw>* draws = nullptr;
  size_t draw_begin = 0, draw_end = 0;
  const tfrag3::BVH* bvh = nullptr;
  const tfrag3::PackedTimeOfDay* colors = nullptr;
  // tfrag keeps its exact packed s16 coordinates (scale 1/1024)
  const std::vector<tfrag3::PackedTfragVertices::Vertex>* tfrag_packed = nullptr;
  // shrub: per-vertex base colour (rgb), multiplied by time of day at runtime
  const std::vector<std::array<uint8_t, 3>>* base_rgb = nullptr;
  // tie envmap second draws: each vertex's normal and envmap tint
  bool envmap = false;
  // ties with all four models (a .tlod): per draw of draws, per group, the
  // instance (into the tree's Bg3TieLod) the group's triangles belong to
  const std::vector<std::vector<uint16_t>>* group_inst = nullptr;
  uint32_t tie_lod = 0;  // the tree's Bg3TieLod
};

// tfrag3 PreloadedVertex::nor: three signed 10-bit fields, x lowest.
Bg3EnvVertex env_vertex(const tfrag3::PreloadedVertex& v) {
  Bg3EnvVertex e{};
  for (int k = 0; k < 3; k++) {
    int c = (int)((v.nor >> (10 * k)) & 0x3ffu);
    if (c & 0x200) c -= 0x400;
    if (c < -511) c = -511;  // GL clamps -512/511 to -1
    e.n[k] = (int16_t)c;
  }
  e.tint[0] = v.r;
  e.tint[1] = v.g;
  e.tint[2] = v.b;
  e.tint[3] = v.a;
  return e;
}

// Largest power-of-two scale (up to 2^12) that keeps every used texture
// coordinate inside s16.
int pick_st_shift(const TreeInput& in) {
  if (in.tfrag_packed) return 10;
  float m = 0;
  for (const auto& v : *in.verts) m = std::max(m, std::max(std::fabs(v.s), std::fabs(v.t)));
  int shift = 12;
  while (shift > 0 && m * (float)(1 << shift) > 32767.f) shift--;
  if (m * (float)(1 << shift) > 32767.f) fail("texture coordinates too large for s16");
  return shift;
}

// strips: the indices as triangle strips, or as a list. Returns whether it
// wrote the tree; not when strips would take no fewer indices.
bool write_tree_as(bool strips, Out& o, const TreeInput& in, uint32_t num_level_textures, Bg3Tree* t,
                   TreeStats* st) {
  *st = TreeStats();
  const auto& V = *in.verts;
  memset(t, 0, sizeof *t);
  t->kind = in.kind;
  t->geo = in.geo;
  t->strips = strips;
  const int shift = pick_st_shift(in);
  st->st_shift = shift;
  t->st_shift = (uint32_t)shift;

  std::vector<Bg3Draw> draws;
  std::vector<Bg3Group> groups;
  struct Seg {
    std::vector<Bg3Vertex> verts;
    std::vector<uint16_t> color;
    std::vector<uint8_t> base;  // shrub: 4 bytes per vertex
    std::vector<Bg3EnvVertex> env;  // tie envmap second draws
    std::vector<uint16_t> idx;
    std::unordered_map<uint32_t, uint16_t> remap;
  };
  std::vector<Seg> segs(1);
  // Vertices the source lists more than once with every attribute equal
  // (neighbouring strips, repeated scenery) are kept once: canon[v] is the
  // first vertex equal to v.
  auto packed_st = [&](uint32_t v, int16_t* s, int16_t* t) {
    if (in.tfrag_packed) {
      *s = (*in.tfrag_packed)[v].s;
      *t = (*in.tfrag_packed)[v].t;
    } else {
      const float k = (float)(1 << shift);
      *s = (int16_t)std::lrint(V[v].s * k);
      *t = (int16_t)std::lrint(V[v].t * k);
    }
  };
  std::vector<uint32_t> canon(V.size());
  {
    struct Key {
      uint32_t w[9];
      bool operator==(const Key& o) const { return !memcmp(w, o.w, sizeof w); }
    };
    struct Hash {
      size_t operator()(const Key& k) const {
        uint64_t h = 1469598103934665603ull;
        for (uint32_t x : k.w) h = (h ^ x) * 1099511628211ull, h ^= h >> 29;
        return (size_t)h;
      }
    };
    std::unordered_map<Key, uint32_t, Hash> first;
    first.reserve(V.size());
    for (uint32_t v = 0; v < V.size(); v++) {
      Key k{};
      memcpy(k.w, &V[v].x, 12);
      int16_t ss, tt;
      packed_st(v, &ss, &tt);
      k.w[3] = (uint16_t)ss | (uint32_t)(uint16_t)tt << 16;
      k.w[4] = V[v].color_index;
      if (in.base_rgb) {
        const auto& b = (*in.base_rgb)[v];
        k.w[5] = b[0] | b[1] << 8 | b[2] << 16;
      }
      if (in.envmap) {
        const Bg3EnvVertex e = env_vertex(V[v]);
        memcpy(k.w + 6, &e, sizeof e);
      }
      canon[v] = first.emplace(k, v).first->second;
    }
  }
  for (size_t di = in.draw_begin; di < in.draw_end; di++) {
    const auto& d = (*in.draws)[di];
    if (d.tree_tex_id < 0) st->anim_draws++;
    if (d.tree_tex_id >= 0 && (uint32_t)d.tree_tex_id >= num_level_textures)
      fail("draw uses a texture the level does not have");
    std::vector<uint32_t> s = draw_stream(d, in.use_strips);
    size_t at = 0;
    Bg3Draw* cur = nullptr;
    std::vector<Tri> part;  // the open group's triangles, in the segment's own vertices
    for (const auto& g : d.vis_groups) {
      if (at + g.num_inds > s.size()) fail("visibility groups overrun the draw");
      std::vector<Tri> tris;
      group_triangles(s, at, at + g.num_inds, in.use_strips, tris);
      at += g.num_inds;
      if (tris.empty()) continue;
      for (Tri& tr : tris)
        for (uint32_t& v : tr.v) {
          if (v >= V.size()) fail("index past the tree's vertices");
          v = canon[v];
        }
      // two corners that are the same vertex: no area, nothing to draw
      tris.erase(std::remove_if(tris.begin(), tris.end(), [](const Tri& x) {
                   return x.v[0] == x.v[1] || x.v[1] == x.v[2] || x.v[0] == x.v[2];
                 }), tris.end());
      if (tris.empty()) continue;
      // Triangles go into the current segment while its vertices fit in
      // 16-bit indices. A group that does not fit starts a new segment (and
      // draw); a group that alone needs more than one segment is split
      // there into several groups with the same visibility node.
      auto fresh_in = [&](const Seg& sg, const Tri* b, const Tri* e) {
        std::vector<uint32_t> seen;
        for (const Tri* tr = b; tr != e; ++tr)
          for (uint32_t v : tr->v)
            if (!sg.remap.count(v)) seen.push_back(v);
        std::sort(seen.begin(), seen.end());
        return (size_t)(std::unique(seen.begin(), seen.end()) - seen.begin());
      };
      auto add_tri = [&](Seg* sg, const Tri& tr) {
        Tri mine;
        for (int c = 0; c < 3; c++) {
          const uint32_t v = tr.v[c];
          auto it = sg->remap.find(v);
          uint16_t local;
          if (it == sg->remap.end()) {
            if (sg->verts.size() >= BG3_MAX_SEGMENT_VERTS) fail("internal: segment overflow");
            local = (uint16_t)sg->verts.size();
            sg->remap[v] = local;
            const auto& pv = V[v];
            int16_t ss, tt;
            packed_st(v, &ss, &tt);
            if (!in.tfrag_packed) {
              const float k = (float)(1 << shift);
              st->st_max_err = std::max(st->st_max_err, (double)std::fabs(ss / k - pv.s));
              st->st_max_err = std::max(st->st_max_err, (double)std::fabs(tt / k - pv.t));
            }
            sg->verts.push_back({pv.x / 4096.f, pv.y / 4096.f, pv.z / 4096.f, ss, tt});
            sg->color.push_back(pv.color_index);
            if (in.base_rgb) {
              const auto& b = (*in.base_rgb)[v];
              sg->base.insert(sg->base.end(), {b[0], b[1], b[2], 0});
            }
            if (in.envmap) sg->env.push_back(env_vertex(pv));
          } else {
            local = it->second;
          }
          mine.v[c] = local;
        }
        part.push_back(mine);
      };
      auto open_draw = [&](Seg* sg) {
        const uint32_t seg_id = (uint32_t)segs.size() - 1;
        if (!cur || cur->segment != seg_id) {
          Bg3Draw nd{};
          nd.mode = d.mode.as_int();
          nd.tex = d.tree_tex_id;
          nd.segment = seg_id;
          nd.first_index = (uint32_t)sg->idx.size();
          nd.first_group = (uint32_t)groups.size();
          draws.push_back(nd);
          cur = &draws.back();
        }
      };
      auto close_group = [&](uint32_t ntris) {
        if (!ntris) return;
        auto& ix = segs.back().idx;
        const size_t begin = ix.size();
        if (strips) {
          // Every strip takes an even number of indices, so that the next
          // starts with the winding it was made with, and ends with its last
          // vertex and the next strip's first: the triangles between the two
          // have no area. That holds from group to group within a draw too,
          // whose groups are drawn in one run where all are in view.
          for (const auto& s : strips_of(part)) {
            if (ix.size() > cur->first_index) ix.back() = (uint16_t)s[0];
            for (uint32_t v : s) ix.push_back((uint16_t)v);
            for (size_t k = 0; k < 2 + s.size() % 2; k++) ix.push_back((uint16_t)s.back());
          }
        } else {
          for (const Tri& tr : part)
            for (uint32_t v : tr.v) ix.push_back((uint16_t)v);
        }
        if (part.size() != ntris) fail("internal: group size");
        part.clear();
        const uint16_t inst =
            in.group_inst ? (*in.group_inst).at(di).at((size_t)(&g - d.vis_groups.data())) : (uint16_t)0;
        Bg3Group bg{(uint32_t)(ix.size() - begin), g.vis_idx_in_pc_bvh, inst};
        groups.push_back(bg);
        cur->num_groups++;
        cur->num_indices += bg.num_inds;
        st->tris += ntris;
      };
      Seg* sg = &segs.back();
      if (sg->verts.size() + fresh_in(*sg, tris.data(), tris.data() + tris.size()) >
              BG3_MAX_SEGMENT_VERTS &&
          !sg->verts.empty()) {
        segs.emplace_back();
        sg = &segs.back();
        cur = nullptr;
      }
      open_draw(sg);
      uint32_t ntris = 0;
      for (const auto& tr : tris) {
        if (sg->verts.size() + fresh_in(*sg, &tr, &tr + 1) > BG3_MAX_SEGMENT_VERTS) {
          close_group(ntris);
          ntris = 0;
          segs.emplace_back();
          sg = &segs.back();
          cur = nullptr;
          open_draw(sg);
        }
        add_tri(sg, tr);
        ntris++;
      }
      close_group(ntris);
    }
    if (at != s.size()) fail("visibility groups do not cover the draw");
  }

  if (strips) {
    size_t n = 0;
    for (const auto& sg : segs) n += sg.idx.size();
    if (n >= 3 * (size_t)st->tris) return false;
  }
  std::vector<Bg3Segment> seg_table;
  for (auto& sg : segs) {
    if (sg.verts.empty()) continue;
    Bg3Segment bs{};
    bs.num_verts = (uint32_t)sg.verts.size();
    bs.verts = o.put_vec(sg.verts, 16);
    bs.color_index = o.put_vec(sg.color, 4);
    bs.num_indices = (uint32_t)sg.idx.size();
    bs.indices = o.put_vec(sg.idx, 16);
    bs.base_rgb = in.base_rgb ? o.put_vec(sg.base, 4) : 0;
    bs.envmap = in.envmap ? o.put_vec(sg.env, 4) : 0;
    seg_table.push_back(bs);
    st->verts_out += bs.num_verts;
    st->indices += bs.num_indices;
  }
  // Drop the empty first segment if a tree has no triangles at all.
  if (seg_table.size() != segs.size() && !segs.empty() && !segs.back().verts.empty())
    fail("internal: empty segment in the middle");
  st->segments = (uint32_t)seg_table.size();

  std::vector<Bg3Node> nodes;
  for (const auto& n : in.bvh->vis_nodes) {
    Bg3Node bn{};
    for (int i = 0; i < 4; i++) bn.sphere[i] = n.bsphere[i];
    bn.child_id = n.child_id;
    bn.my_id = n.my_id;
    bn.num_kids = n.num_kids;
    bn.flags = n.flags;
    nodes.push_back(bn);
  }
  for (const auto& g : groups)
    if (g.vis_idx != 0xffff && g.vis_idx >= nodes.size()) fail("group names a missing node");

  t->num_segments = (uint32_t)seg_table.size();
  t->segments = o.put_vec(seg_table);
  t->num_draws = (uint32_t)draws.size();
  t->draws = o.put_vec(draws);
  t->num_groups = (uint32_t)groups.size();
  t->groups = o.put_vec(groups);
  t->num_nodes = (uint32_t)nodes.size();
  t->nodes = o.put_shared(nodes);
  t->first_leaf = in.bvh->first_leaf_node;
  t->last_leaf = in.bvh->last_leaf_node;
  t->first_root = in.bvh->first_root;
  t->num_roots = in.bvh->num_roots;
  t->only_children = in.bvh->only_children;
  t->tod_colors = in.colors->color_count;
  if (in.colors->data.size() != (size_t)((in.colors->color_count + 3) / 4) * 128)
    fail("time-of-day table has an unexpected size");
  t->tod = o.put_shared(in.colors->data);
  t->tod_size = (uint32_t)in.colors->data.size();
  t->num_tris = st->tris;
  t->tie_lod = in.tie_lod;
  return true;
}

void write_tree(Out& o, const TreeInput& in, uint32_t num_level_textures, Bg3Tree* t, TreeStats* st) {
  if (!write_tree_as(true, o, in, num_level_textures, t, st))
    write_tree_as(false, o, in, num_level_textures, t, st);
}


// ---- merc -----------------------------------------------------------------
// OpenGOAL's Merc2 draws each MercDraw as a triangle strip with primitive
// restart (UINT32_MAX) unless no_strip is set. These helpers turn that into
// plain triangles over the group's vertex list, keeping strip winding.
std::vector<std::array<uint32_t, 3>> merc_triangles(const std::vector<uint32_t>& idx,
                                                    uint32_t first, uint32_t count,
                                                    bool no_strip) {
  if ((uint64_t)first + count > idx.size()) fail("merc draw past its indices");
  std::vector<std::array<uint32_t, 3>> out;
  if (no_strip) {
    if (count % 3) fail("merc triangle draw not a multiple of 3");
    for (uint32_t i = 0; i < count; i += 3)
      out.push_back({idx[first + i], idx[first + i + 1], idx[first + i + 2]});
    return out;
  }
  uint32_t run = 0, a = 0, b = 0;
  for (uint32_t i = 0; i < count; i++) {
    uint32_t v = idx[first + i];
    if (v == UINT32_MAX) {
      run = 0;
      continue;
    }
    if (run >= 2) {
      std::array<uint32_t, 3> t = (run & 1) ? std::array<uint32_t, 3>{b, a, v}
                                             : std::array<uint32_t, 3>{a, b, v};
      if (t[0] != t[1] && t[1] != t[2] && t[0] != t[2]) out.push_back(t);
    }
    a = b;
    b = v;
    run++;
  }
  return out;
}

// Bone slots a vertex really uses (Merc2 skips weight-0 slots).
int merc_vertex_bones(const tfrag3::MercVertex& v, uint8_t out[3]) {
  int n = 0;
  for (int k = 0; k < 3; k++) {
    if (k > 0 && !(v.weights[k] > 0)) continue;
    bool dup = false;
    for (int j = 0; j < n; j++) dup |= out[j] == v.mats[k];
    if (!dup) out[n++] = v.mats[k];
  }
  return n;
}

void quantize_weights(const float w[3], uint8_t out[4]) {
  float c[3];
  for (int k = 0; k < 3; k++) c[k] = (k == 0 || w[k] > 0) ? std::max(0.f, w[k]) : 0.f;
  float sum = c[0] + c[1] + c[2];
  if (!(sum > 0)) {
    out[0] = 255; out[1] = out[2] = out[3] = 0;
    return;
  }
  int q1 = (int)std::lround(c[1] / sum * 255.f), q2 = (int)std::lround(c[2] / sum * 255.f);
  q1 = std::clamp(q1, 0, 255);
  q2 = std::clamp(q2, 0, 255 - q1);
  out[0] = (uint8_t)(255 - q1 - q2);
  out[1] = (uint8_t)q1;
  out[2] = (uint8_t)q2;
  out[3] = 0;
}

struct MercStats {
  uint32_t models = 0, tris = 0, verts_in = 0, verts_out = 0, batches = 0, draws = 0;
  uint32_t mod_models = 0, envmap_models = 0, eye_draws = 0, blerc_effects = 0;
};

Bg3MercModel write_merc_model(Out& o, const tfrag3::MercModelGroup& g, const tfrag3::MercModel& m,
                              uint32_t num_level_textures, MercStats* st) {
  Bg3MercModel bm{};
  if (m.name.size() >= sizeof bm.name) fail("merc model name too long: " + m.name);
  memcpy(bm.name, m.name.data(), m.name.size());
  // texture coordinate scale for the whole model
  float max_st = 0;
  for (const auto& e : m.effects)
    for (const auto& d : e.all_draws)
      for (uint32_t i = 0; i < d.index_count; i++) {
        uint32_t v = g.indices.at(d.first_index + i);
        if (v == UINT32_MAX) continue;
        const auto& mv = g.vertices.at(v);
        max_st = std::max({max_st, std::fabs(mv.st[0]), std::fabs(mv.st[1])});
      }
  // Effects the game may change (texture scroll moves coordinates by up to
  // a whole texture) keep room for that.
  bool any_mod = false;
  for (const auto& e : m.effects) any_mod |= e.has_mod_draw;
  if (any_mod) max_st += 2.f;
  int shift = 12;
  while (shift > 0 && max_st * (float)(1 << shift) > 32767.f) shift--;
  bm.st_shift = (uint32_t)shift;
  bm.xyz_scale = m.xyz_scale;
  bm.st_vif_add = m.st_vif_add;
  bm.st_magic = m.st_magic;

  std::vector<Bg3MercVertex> verts;
  std::vector<uint16_t> inds;
  std::vector<Bg3MercBatch> batches;
  std::vector<Bg3MercDraw> draws;
  std::vector<Bg3MercEffect> effects;
  uint32_t max_slot = 0;
  std::vector<uint8_t> seen_global(g.vertices.size(), 0);

  // One MercDraw into batches. vtx(i) is the vertex index i names: the
  // group's vertices for normal and fixed draws, the effect's modifiable
  // vertices for mod draws. Mod draws index their own region of the model's
  // vertices (rel_base); region_src records the mod vertex of each copy.
  auto emit_draw = [&](const tfrag3::MercDraw& d, uint32_t num_src,
                       const std::function<const tfrag3::MercVertex&(uint32_t)>& vtx,
                       uint32_t rel_base, std::vector<uint16_t>* region_src, bool global) {
    if (d.tree_tex_id >= 0 && (uint32_t)d.tree_tex_id >= num_level_textures)
      fail("merc draw texture out of range in " + m.name);
    Bg3MercDraw bd{};
    bd.mode = d.mode.as_int();
    bd.tex = d.tree_tex_id;
    bd.eye_id = d.eye_id;
    bd.first_batch = (uint32_t)batches.size();
    if (d.eye_id != 0xff) st->eye_draws++;
    auto tris = merc_triangles(g.indices, d.first_index, d.index_count, d.no_strip);
    Bg3MercBatch cur{};
    std::unordered_map<uint32_t, uint16_t> local;
    auto slot_of = [&](uint8_t bone) -> int {
      for (int j = 0; j < cur.num_bones; j++)
        if (cur.bone[j] == bone) return j;
      return -1;
    };
    auto close = [&]() {
      cur.num_indices = (uint32_t)inds.size() - cur.first_index;
      if (cur.num_indices) batches.push_back(cur);
      cur = Bg3MercBatch{};
      cur.first_index = (uint32_t)inds.size();
      local.clear();
    };
    cur.first_index = (uint32_t)inds.size();
    for (const auto& t : tris) {
      uint8_t need[9];
      int n = 0;
      for (uint32_t v : t) {
        if (v >= num_src) fail("merc index out of range in " + m.name);
        uint8_t b[3];
        int nb = merc_vertex_bones(vtx(v), b);
        for (int k = 0; k < nb; k++) {
          bool dup = false;
          for (int j = 0; j < n; j++) dup |= need[j] == b[k];
          if (!dup) need[n++] = b[k];
        }
      }
      int extra = 0;
      for (int j = 0; j < n; j++) extra += slot_of(need[j]) < 0;
      if (cur.num_bones + extra > (int)BG3_MERC_MAX_BONES) close();
      for (int j = 0; j < n; j++)
        if (slot_of(need[j]) < 0) cur.bone[cur.num_bones++] = need[j];
      for (uint32_t v : t) {
        auto it = local.find(v);
        if (it == local.end()) {
          if (verts.size() >= 65535) fail("merc model over 65535 vertices: " + m.name);
          const auto& mv = vtx(v);
          if (global && !seen_global[v]) {
            seen_global[v] = 1;
            st->verts_in++;
          }
          Bg3MercVertex q{};
          q.x = mv.pos[0];
          q.y = mv.pos[1];
          q.z = mv.pos[2];
          q.s = (int16_t)std::lround(mv.st[0] * (float)(1 << shift));
          q.t = (int16_t)std::lround(mv.st[1] * (float)(1 << shift));
          memcpy(q.rgba, mv.rgba, 4);
          for (int k = 0; k < 3; k++)
            q.n[k] = (int8_t)std::clamp((int)std::lround(mv.normal[k] * 127.f), -127, 127);
          quantize_weights(mv.weights, q.w);
          for (int k = 0; k < 3; k++) {
            int sl = (k == 0 || mv.weights[k] > 0) ? slot_of(mv.mats[k]) : -1;
            if (q.w[k] == 0) sl = 0;
            if (sl < 0) fail("merc vertex bone missing from its batch");
            q.bone[k] = (uint8_t)sl;
            if (k == 0 || mv.weights[k] > 0) max_slot = std::max<uint32_t>(max_slot, mv.mats[k]);
          }
          local[v] = (uint16_t)(verts.size() - rel_base);
          verts.push_back(q);
          if (region_src) region_src->push_back((uint16_t)v);
        }
        inds.push_back(local[v]);
      }
      st->tris++;
      bm.num_tris++;
    }
    close();
    bd.num_batches = (uint32_t)batches.size() - bd.first_batch;
    draws.push_back(bd);
  };

  // Effects are written first; their modifiable-vertex tables after.
  std::vector<std::vector<uint16_t>> region_srcs(m.effects.size());
  for (size_t ei = 0; ei < m.effects.size(); ei++) {
    const auto& e = m.effects[ei];
    Bg3MercEffect be{};
    be.first_draw = (uint32_t)draws.size();
    be.has_envmap = e.has_envmap;
    be.has_mod_draw = e.has_mod_draw;
    be.envmap_mode = e.envmap_mode.as_int();
    be.envmap_tex = (int32_t)e.envmap_texture;
    auto global_vtx = [&](uint32_t i) -> const tfrag3::MercVertex& { return g.vertices[i]; };
    for (const auto& d : e.all_draws)
      emit_draw(d, (uint32_t)g.vertices.size(), global_vtx, 0, nullptr, true);
    be.num_draws = (uint32_t)draws.size() - be.first_draw;
    if (e.has_mod_draw) {
      // Merc2's modifiable path: fixed draws over the group's vertices,
      // then mod draws over effect.mod.vertices, which blerc rewrites.
      if (e.mod.vertices.size() > 65535) fail("merc effect over 65535 mod vertices: " + m.name);
      for (const auto& d : e.mod.fix_draw)
        emit_draw(d, (uint32_t)g.vertices.size(), global_vtx, 0, nullptr, true);
      be.num_fix_draws = (uint32_t)draws.size() - be.first_draw - be.num_draws;
      be.mod_first_vert = (uint32_t)verts.size();
      auto mod_vtx = [&](uint32_t i) -> const tfrag3::MercVertex& { return e.mod.vertices[i]; };
      for (const auto& d : e.mod.mod_draw)
        emit_draw(d, (uint32_t)e.mod.vertices.size(), mod_vtx, be.mod_first_vert,
                  &region_srcs[ei], false);
      be.num_mod_draws =
          (uint32_t)draws.size() - be.first_draw - be.num_draws - be.num_fix_draws;
      be.mod_num_verts = (uint32_t)verts.size() - be.mod_first_vert;
      be.num_mod_vertices = (uint32_t)e.mod.vertices.size();
    }
    effects.push_back(be);
    if (e.has_mod_draw) st->mod_models++;
    if (e.has_envmap) st->envmap_models++;
  }
  // For each effect with mod draws: the copies of each mod vertex (sorted
  // by mod vertex, offsets per mod vertex) and OpenGOAL's blerc streams as
  // its extractor packed them.
  for (size_t ei = 0; ei < m.effects.size(); ei++) {
    const auto& e = m.effects[ei];
    Bg3MercEffect& be = effects[ei];
    if (!e.has_mod_draw) continue;
    const auto& src = region_srcs[ei];
    std::vector<uint32_t> first(be.num_mod_vertices + 1, 0);
    for (uint16_t v : src) first[v + 1]++;
    for (uint32_t i = 0; i < be.num_mod_vertices; i++) first[i + 1] += first[i];
    std::vector<uint16_t> list(src.size());
    std::vector<uint32_t> fill(first.begin(), first.end() - 1);
    for (size_t r = 0; r < src.size(); r++) list[fill[src[r]]++] = (uint16_t)r;
    be.mod_copy_first = o.put_vec(first, 4);
    be.mod_copy_list = o.put_vec(list, 4);
    // blerc: int stream [target index..., terminator, dest] per vertex,
    // float stream [base, target...] of 8 floats each
    uint32_t nf = 0;
    const auto& bi = e.mod.blerc.int_data;
    for (size_t i = 0; i < bi.size();) {
      nf++;  // base
      while (i < bi.size() && bi[i] != tfrag3::Blerc::kTargetIdxTerminator) {
        if (bi[i] >= 40) fail("blerc target index past the game's 40 weights in " + m.name);
        nf++;
        i++;
      }
      if (i + 1 >= bi.size()) fail("blerc stream cut short in " + m.name);
      if (bi[i + 1] >= be.num_mod_vertices) fail("blerc vertex past the mod vertices in " + m.name);
      i += 2;
    }
    if (nf != e.mod.blerc.float_data.size()) fail("blerc streams disagree in " + m.name);
    be.num_blerc_int = (uint32_t)bi.size();
    be.blerc_int = o.put_vec(bi, 4);
    be.num_blerc_float = nf;
    be.blerc_float = o.put(e.mod.blerc.float_data.data(), nf * 32u, 16);
    if (nf) st->blerc_effects++;
    // update-verts map, as OpenGOAL's extractor left it
    if (e.mod.vertex_lump4_addr.size() != e.mod.vertices.size())
      fail("mod vertex lump4 table size in " + m.name);
    std::vector<uint8_t> mask(e.mod.fragment_mask.begin(), e.mod.fragment_mask.end());
    be.num_frag_mask = (uint32_t)mask.size();
    be.frag_mask = o.put_vec(mask, 4);
    be.expect_vidx_end = e.mod.expect_vidx_end;
    be.lump4 = o.put_vec(e.mod.vertex_lump4_addr, 4);
  }
  bm.max_bones = max_slot + 1;
  bm.num_effects = (uint32_t)effects.size();
  bm.effects = o.put_vec(effects);
  bm.num_draws = (uint32_t)draws.size();
  bm.draws = o.put_vec(draws);
  bm.num_batches = (uint32_t)batches.size();
  bm.batches = o.put_vec(batches);
  bm.num_verts = (uint32_t)verts.size();
  bm.verts = o.put_vec(verts, 16);
  bm.num_indices = (uint32_t)inds.size();
  bm.indices = o.put_vec(inds, 16);
  st->models++;
  st->verts_out += bm.num_verts;
  st->batches += bm.num_batches;
  st->draws += bm.num_draws;
  return bm;
}

// ---- tie wind ---------------------------------------------------------------
// One TieTree's instanced wind draws. Tie3 draws each instance group as a
// triangle strip with primitive restart, with the instance's wind-bent
// matrix; here each group becomes a triangle list over the tree's own
// prototype-space vertices.
struct WindStats {
  uint32_t trees = 0, instances = 0, groups = 0, tris = 0, verts = 0;
};

// A tree whose wind draws use more than 65535 vertices (PICA indices are
// 16-bit) is written as several Bg3WindTrees, split between instance
// groups: *at_draw / *at_group say where this part starts and, on return,
// where the next one does (*at_draw == number of draws when done). Each
// part carries the whole instance list, so its wind state advances exactly
// as the others' do.
bool write_wind_tree(Out& o, const tfrag3::TieTree& tree, uint32_t num_level_textures,
                     Bg3WindTree* wt, WindStats* st, size_t* at_draw, size_t* at_group) {
  memset(wt, 0, sizeof *wt);
  if (tree.instanced_wind_draws.empty()) { *at_draw = 0; return false; }
  const auto& V = tree.unpacked.vertices;
  std::vector<Bg3Vertex> verts;
  std::vector<uint16_t> color;
  std::vector<uint16_t> inds;
  std::vector<Bg3WindDraw> draws;
  std::vector<Bg3WindGroup> groups;
  std::unordered_map<uint32_t, uint16_t> remap;
  float max_st = 0;
  for (const auto& d : tree.instanced_wind_draws)
    for (uint32_t v : d.vertex_index_stream)
      if (v != UINT32_MAX) {
        if (v >= V.size()) fail("wind draw index past the tree's vertices");
        max_st = std::max({max_st, std::fabs(V[v].s), std::fabs(V[v].t)});
      }
  int shift = 12;
  while (shift > 0 && max_st * (float)(1 << shift) > 32767.f) shift--;
  bool full = false;
  size_t di = *at_draw;
  for (; di < tree.instanced_wind_draws.size() && !full; di++) {
    const auto& d = tree.instanced_wind_draws[di];
    if (d.tree_tex_id >= 0 && (uint32_t)d.tree_tex_id >= num_level_textures)
      fail("wind draw uses a texture the level does not have");
    Bg3WindDraw bd{};
    bd.mode = d.mode.as_int();
    bd.tex = d.tree_tex_id;
    bd.first_group = (uint32_t)groups.size();
    size_t at = 0;
    const size_t first_gi = di == *at_draw ? *at_group : 0;
    for (size_t gi = 0; gi < d.instance_groups.size(); gi++) {
      const auto& g = d.instance_groups[gi];
      if (at + g.num > d.vertex_index_stream.size()) fail("wind groups overrun the draw");
      if (g.instance_idx >= tree.wind_instance_info.size()) fail("wind group instance");
      const size_t g_at = at;
      at += g.num;
      if (gi < first_gi) continue;
      auto tris = merc_triangles(d.vertex_index_stream, (uint32_t)g_at, g.num, false);
      if (tris.empty()) continue;
      {
        std::vector<uint32_t> seen;
        for (const auto& t : tris)
          for (uint32_t v : t)
            if (!remap.count(v)) seen.push_back(v);
        std::sort(seen.begin(), seen.end());
        const size_t fresh = std::unique(seen.begin(), seen.end()) - seen.begin();
        if (verts.size() + fresh > BG3_MAX_SEGMENT_VERTS) {
          if (verts.empty()) fail("wind group over 65535 vertices");
          *at_draw = di;
          *at_group = gi;
          full = true;
          at = d.vertex_index_stream.size();
          break;
        }
      }
      Bg3WindGroup bg{};
      bg.instance = g.instance_idx;
      bg.vis_idx = g.vis_idx >= tree.bvh.vis_nodes.size() ? 0xffff : (uint16_t)g.vis_idx;
      bg.first_index = (uint32_t)inds.size();
      for (const auto& t : tris)
        for (uint32_t v : t) {
          auto it = remap.find(v);
          if (it == remap.end()) {
            const auto& pv = V[v];
            Bg3Vertex q{};
            q.x = pv.x / 4096.f;
            q.y = pv.y / 4096.f;
            q.z = pv.z / 4096.f;
            q.s = (int16_t)std::lround(pv.s * (float)(1 << shift));
            q.t = (int16_t)std::lround(pv.t * (float)(1 << shift));
            it = remap.emplace(v, (uint16_t)verts.size()).first;
            verts.push_back(q);
            color.push_back((uint16_t)pv.color_index);
          }
          inds.push_back(it->second);
        }
      bg.num_indices = (uint32_t)inds.size() - bg.first_index;
      st->tris += bg.num_indices / 3;
      groups.push_back(bg);
    }
    if (at != d.vertex_index_stream.size()) fail("wind groups do not cover the draw");
    bd.num_groups = (uint32_t)groups.size() - bd.first_group;
    if (bd.num_groups) draws.push_back(bd);
  }
  if (!full) { *at_draw = tree.instanced_wind_draws.size(); *at_group = 0; }
  if (draws.empty()) return false;
  std::vector<Bg3WindInstance> insts;
  for (const auto& wi : tree.wind_instance_info) {
    Bg3WindInstance bi{};
    for (int c = 0; c < 4; c++)
      for (int r = 0; r < 4; r++) bi.m[c][r] = wi.matrix[c][r] / (c == 3 && r < 3 ? 4096.f : 1.f);
    bi.wind_idx = wi.wind_idx;
    bi.stiffness = wi.stiffness;
    insts.push_back(bi);
  }
  std::vector<Bg3Node> nodes;
  for (const auto& n : tree.bvh.vis_nodes) {
    Bg3Node bn{};
    for (int k = 0; k < 4; k++) bn.sphere[k] = n.bsphere[k];
    bn.child_id = n.child_id;
    bn.my_id = n.my_id;
    bn.num_kids = n.num_kids;
    bn.flags = n.flags;
    nodes.push_back(bn);
  }
  for (uint16_t ci : color)
    if (ci >= tree.colors.color_count) fail("wind colour index past the palette");
  wt->num_verts = (uint32_t)verts.size();
  wt->verts = o.put_vec(verts, 16);
  wt->color_index = o.put_vec(color, 2);
  wt->num_indices = (uint32_t)inds.size();
  wt->indices = o.put_vec(inds, 16);
  wt->num_draws = (uint32_t)draws.size();
  wt->draws = o.put_vec(draws);
  wt->num_groups = (uint32_t)groups.size();
  wt->groups = o.put_vec(groups);
  wt->num_instances = (uint32_t)insts.size();
  wt->instances = o.put_vec(insts, 16);
  wt->num_nodes = (uint32_t)nodes.size();
  wt->nodes = o.put_shared(nodes);
  wt->tod_colors = tree.colors.color_count;
  if (tree.colors.data.size() != (size_t)((tree.colors.color_count + 3) / 4) * 128)
    fail("time-of-day table has an unexpected size");
  wt->tod = o.put_shared(tree.colors.data);
  wt->tod_size = (uint32_t)tree.colors.data.size();
  wt->st_shift = (uint32_t)shift;
  wt->num_tris = (uint32_t)(inds.size() / 3);
  st->trees++;
  st->instances += wt->num_instances;
  st->groups += wt->num_groups;
  st->verts += wt->num_verts;
  return true;
}
// The tree's draws with the .tlod's groups, one or more per instance, in the
// same order and covering the same indices. Checked against the .fr3: the
// .tlod's groups moved to each instance's parent node and merged as OpenGOAL
// merges them must be the .fr3's own groups, exactly.
void tie_lod_draws(const tfrag3::TieTree& tree, const TieLodTree& side, std::vector<tfrag3::StripDraw>* out,
                   std::vector<std::vector<uint16_t>>* group_inst) {
  if (side.draws.size() != tree.static_draws.size()) fail("the .tlod's draws are not the .fr3's");
  if (side.instances.empty()) fail("the .tlod's tree has no instances");
  const uint32_t first_id = side.instances[0].id;
  for (size_t i = 0; i < side.instances.size(); i++)
    if (side.instances[i].id != first_id + i || side.instances[i].proto >= side.protos.size())
      fail("the .tlod's instances");
  // as OpenGOAL's extract_tie: an instance's parent is the leaf node it hangs from
  std::unordered_map<uint32_t, uint16_t> parent;
  for (size_t n = 0; n < tree.bvh.vis_nodes.size(); n++) {
    const auto& node = tree.bvh.vis_nodes[n];
    if (node.flags == 0)
      for (int k = 0; k < node.num_kids; k++) parent[node.child_id + k] = (uint16_t)n;
  }
  out->clear();
  group_inst->clear();
  for (size_t di = 0; di < tree.static_draws.size(); di++) {
    const auto& d = tree.static_draws[di];
    tfrag3::StripDraw nd = d;
    nd.vis_groups.clear();
    std::vector<uint16_t> inst;
    std::vector<tfrag3::StripDraw::VisGroup> merged;
    for (const auto& g : side.draws[di]) {
      tfrag3::StripDraw::VisGroup vg;
      auto p = parent.find(g.id);
      vg.vis_idx_in_pc_bvh = p == parent.end() ? (uint16_t)UINT16_MAX : p->second;
      vg.tie_proto_idx = g.proto;
      vg.num_tris = g.num_tris;
      vg.num_inds = g.num_inds;
      nd.vis_groups.push_back(vg);
      const uint32_t i = (uint32_t)g.id - first_id;
      if (g.id < first_id || i >= side.instances.size()) fail("a .tlod group names no instance");
      if (side.instances[i].proto != g.proto) fail("a .tlod group's prototype is not its instance's");
      inst.push_back(p == parent.end() ? (uint16_t)0xffff : (uint16_t)i);
      if (!merged.empty() && merged.back().vis_idx_in_pc_bvh == vg.vis_idx_in_pc_bvh &&
          merged.back().tie_proto_idx == vg.tie_proto_idx) {
        merged.back().num_tris += vg.num_tris;
        merged.back().num_inds += vg.num_inds;
      } else {
        merged.push_back(vg);
      }
    }
    if (merged.size() != d.vis_groups.size()) fail("the .tlod's groups are not the .fr3's");
    for (size_t k = 0; k < merged.size(); k++)
      if (merged[k].vis_idx_in_pc_bvh != d.vis_groups[k].vis_idx_in_pc_bvh ||
          merged[k].tie_proto_idx != d.vis_groups[k].tie_proto_idx ||
          merged[k].num_tris != d.vis_groups[k].num_tris || merged[k].num_inds != d.vis_groups[k].num_inds)
        fail("the .tlod's groups are not the .fr3's");
    out->push_back(std::move(nd));
    group_inst->push_back(std::move(inst));
  }
}

uint32_t write_tie_lod_table(Out& o, const tfrag3::TieTree& tree, const TieLodTree& side) {
  std::unordered_map<uint32_t, uint16_t> parent;
  for (size_t n = 0; n < tree.bvh.vis_nodes.size(); n++) {
    const auto& node = tree.bvh.vis_nodes[n];
    if (node.flags == 0)
      for (int k = 0; k < node.num_kids; k++) parent[node.child_id + k] = (uint16_t)n;
  }
  std::vector<Bg3TieInstance> in;
  for (const auto& x : side.instances) {
    Bg3TieInstance b{};
    for (int i = 0; i < 4; i++) b.sphere[i] = x.sphere[i];
    b.vis_id = x.id;
    b.proto = x.proto;
    auto p = parent.find(x.id);
    b.parent = p == parent.end() ? (uint16_t)0xffff : p->second;
    if (!(b.sphere[3] >= 0.f)) fail("a .tlod instance's sphere");
    in.push_back(b);
  }
  std::vector<Bg3TieProto> pr;
  for (const auto& x : side.protos) {
    Bg3TieProto b{};
    b.flags = x.flags;
    for (int i = 0; i < 4; i++) b.dists[i] = x.dists[i];
    b.envmap_rfade = x.envmap_rfade;
    b.envmap_fade_far = x.envmap_fade_far;
    pr.push_back(b);
  }
  Bg3TieLod lod{};
  lod.num_instances = (uint32_t)in.size();
  lod.instances = o.put_vec(in, 16);
  lod.num_protos = (uint32_t)pr.size();
  lod.protos = o.put_vec(pr, 4);
  return o.put(&lod, sizeof lod);
}
}  // namespace

// Converts a decoded level. Exposed for the self-test.
std::vector<uint8_t> convert_level(const tfrag3::Level& lev, const std::string& name, bool report,
                                   int tie_geos) {
  if (lev.version != BG3_TFRAG3_VERSION || lev.version2 != BG3_TFRAG3_VERSION)
    fail("fr3 version " + std::to_string(lev.version) + " does not match the pinned " +
         std::to_string(BG3_TFRAG3_VERSION));
  Out o;
  Bg3Header h{};
  h.magic = BG3_MAGIC;
  h.version = BG3_VERSION;
  h.tfrag3_version = lev.version;
  snprintf(h.level, sizeof h.level, "%s", name.c_str());
  o.put(&h, sizeof h);

  std::vector<Bg3Texture> texs;
  std::vector<TexChoices> made(lev.textures.size());
  uint64_t tex_bytes = 0;
  const auto uses = texture_uses(lev, tie_geos);
  {
    // the block search is slow, so textures are done side by side
    const size_t n = lev.textures.size();
    const bool compress = g_texture_bytes != UINT64_MAX;
    std::vector<std::string> error(n);
    std::atomic<size_t> next{0};
    auto work = [&] {
      for (size_t i; (i = next++) < n;) try {
          made[i] = texture_choices(lev.textures[i], uses[i], compress);
        } catch (const std::exception& e) {
          error[i] = e.what();
        }
    };
    std::vector<std::thread> pool;
    for (unsigned k = 1; k < std::thread::hardware_concurrency(); k++) pool.emplace_back(work);
    work();
    for (auto& th : pool) th.join();
    for (const auto& e : error)
      if (!e.empty()) fail(e);
    const uint64_t sum = pick_textures(made, g_texture_bytes);
    if (report) report_textures(lev, uses, made, sum);
    for (size_t i = 0; i < n; i++) {
      const auto& way = made[i].way[made[i].pick];
      auto& t = made[i].tex;
      t.fmt = way.fmt;
      t.alpha_max = way.alpha_max;
      t.combo_id = lev.textures[i].combo_id;
      t.size = (uint32_t)way.data.size();  // its data goes last, below
      texs.push_back(t);
      tex_bytes += t.size;
    }
  }

  std::vector<Bg3Tree> trees;
  auto add = [&](const TreeInput& in, const char* label) {
    Bg3Tree bt;
    TreeStats st;
    write_tree(o, in, (uint32_t)lev.textures.size(), &bt, &st);
    if (!bt.num_draws) return;
    trees.push_back(bt);
    if (report)
      printf("tree geo=%d kind=%s draws=%u tris=%u verts=%u segments=%u nodes=%u tod=%u "
             "indices=%u%s anim_draws=%u st_shift=%d st_err=%.6f\n",
             in.geo, label, bt.num_draws, st.tris, st.verts_out, st.segments, bt.num_nodes,
             bt.tod_colors, st.indices, bt.strips ? " in strips" : "", st.anim_draws, st.st_shift, st.st_max_err);
  };
  for (int geo = 0; geo < tfrag3::TFRAG_GEOS; geo++) {
    for (const auto& src : lev.tfrag_trees[geo]) {
      tfrag3::TfragTree tree = src;  // unpack() fills the unpacked copy
      tree.unpack();
      TreeInput in;
      in.kind = (uint8_t)tree.kind;
      in.geo = (uint8_t)geo;
      in.use_strips = tree.use_strips;
      in.verts = &tree.unpacked.vertices;
      in.draws = &tree.draws;
      in.draw_end = tree.draws.size();
      in.bvh = &tree.bvh;
      in.colors = &tree.colors;
      in.tfrag_packed = &tree.packed_vertices.vertices;
      add(in, tfrag3::tfrag_tree_names[(int)tree.kind]);
    }
  }
  // tie: static (deinstanced) draws, one BG3 tree per draw category. Wind
  // (instanced) draws need per-frame matrices and are counted, not written.
  static const uint8_t tie_kind[tfrag3::kNumTieCategories] = {
      BG3_KIND_TIE_NORMAL, BG3_KIND_TIE_TRANS, BG3_KIND_TIE_WATER,
      BG3_KIND_TIE_NORMAL, BG3_KIND_TIE_TRANS, BG3_KIND_TIE_WATER,
      BG3_KIND_TIE_ENVMAP_SECOND, BG3_KIND_TIE_ENVMAP_SECOND_TRANS,
      BG3_KIND_TIE_ENVMAP_SECOND_WATER};
  static const char* tie_label[tfrag3::kNumTieCategories] = {
      "tie-normal", "tie-trans", "tie-water", "tie-normal-envmap", "tie-trans-envmap",
      "tie-water-envmap", "tie-envmap-2", "tie-trans-envmap-2", "tie-water-envmap-2"};
  WindStats ws;
  std::vector<Bg3WindTree> wind_trees;
  // With a .tlod every model of every tie is kept, and each group names its
  // instance; one Bg3TieLod per source tree, shared by its models' trees.
  std::map<uint32_t, uint32_t> lod_at;                    // tree index -> its Bg3TieLod
  std::map<uint32_t, const TieLodTree*> lod_first;        // the record it was made from
  for (int geo = 0; geo < tie_geos; geo++) {
    for (size_t tree_index = 0; tree_index < lev.tie_trees[geo].size(); tree_index++) {
      const auto& src = lev.tie_trees[geo][tree_index];
      tfrag3::TieTree tree = src;
      tree.unpack();
      // wind (instanced) draws: model 0 only, as before (see TIE-DISTANCE.md)
      Bg3WindTree wt;
      for (size_t at_draw = 0, at_group = 0; geo == 0 && at_draw < tree.instanced_wind_draws.size();)
        if (write_wind_tree(o, tree, (uint32_t)lev.textures.size(), &wt, &ws, &at_draw, &at_group))
          wind_trees.push_back(wt);
      std::vector<tfrag3::StripDraw> lod_draws;
      std::vector<std::vector<uint16_t>> group_inst;
      uint32_t tie_lod = 0;
      if (!g_tie_lod.empty()) {
        auto it = g_tie_lod.find({geo, (uint32_t)tree_index});
        if (it == g_tie_lod.end())
          fail("the .tlod has no tie tree " + std::to_string(tree_index) + " of model " + std::to_string(geo));
        const TieLodTree& side = it->second;
        tie_lod_draws(tree, side, &lod_draws, &group_inst);
        auto first = lod_first.find((uint32_t)tree_index);
        if (first == lod_first.end()) {
          lod_first[(uint32_t)tree_index] = &side;
          lod_at[(uint32_t)tree_index] = tie_lod = write_tie_lod_table(o, tree, side);
        } else {
          if (first->second->instances != side.instances || first->second->protos != side.protos)
            fail("the .tlod's models of one tie tree have other instances");
          tie_lod = lod_at[(uint32_t)tree_index];
        }
      }
      for (int c = 0; c < tfrag3::kNumTieCategories; c++) {
        TreeInput in;
        in.kind = tie_kind[c];
        in.envmap = c >= 6;
        in.geo = (uint8_t)geo;
        in.use_strips = tree.use_strips;
        in.verts = &tree.unpacked.vertices;
        in.draws = tie_lod ? &lod_draws : &tree.static_draws;
        if (tie_lod) {
          in.group_inst = &group_inst;
          in.tie_lod = tie_lod;
        }
        in.draw_begin = tree.category_draw_indices[c];
        in.draw_end = tree.category_draw_indices[c + 1];
        if (in.draw_end > tree.static_draws.size() || in.draw_begin > in.draw_end)
          fail("tie category range");
        in.bvh = &tree.bvh;
        in.colors = &tree.colors;
        if (in.draw_begin != in.draw_end) add(in, tie_label[c]);
      }
    }
  }
  if (report)
    printf("tie wind trees=%u instances=%u groups=%u tris=%u verts=%u\n", ws.trees, ws.instances,
           ws.groups, ws.tris, ws.verts);
  // shrub: each ShrubDraw is one strip stream over the tree's index list,
  // always drawn (OpenGOAL has no visibility data for shrubs either).
  for (const auto& src : lev.shrub_trees) {
    tfrag3::ShrubTree tree = src;
    tree.unpack();
    std::vector<tfrag3::PreloadedVertex> verts(tree.unpacked.vertices.size());
    std::vector<std::array<uint8_t, 3>> base(verts.size());
    for (size_t i = 0; i < verts.size(); i++) {
      const auto& u = tree.unpacked.vertices[i];
      verts[i].x = u.x;
      verts[i].y = u.y;
      verts[i].z = u.z;
      // shrub's are in 1/4096 of a texture (shrub.vert divides them)
      verts[i].s = u.s / 4096.f;
      verts[i].t = u.t / 4096.f;
      verts[i].color_index = u.color_index;
      base[i] = {u.rgba_base[0], u.rgba_base[1], u.rgba_base[2]};
    }
    std::vector<tfrag3::StripDraw> draws;
    for (const auto& sd : tree.static_draws) {
      if ((size_t)sd.first_index_index + sd.num_indices > tree.indices.size())
        fail("shrub draw past its indices");
      tfrag3::StripDraw d;
      d.mode = sd.mode;
      d.tree_tex_id = (int32_t)sd.tree_tex_id;
      d.plain_indices.assign(tree.indices.begin() + sd.first_index_index,
                             tree.indices.begin() + sd.first_index_index + sd.num_indices);
      tfrag3::StripDraw::VisGroup g;
      g.num_inds = sd.num_indices;
      g.vis_idx_in_pc_bvh = 0xffff;
      d.vis_groups.push_back(g);
      draws.push_back(d);
    }
    tfrag3::BVH none;
    TreeInput in;
    in.kind = BG3_KIND_SHRUB;
    in.geo = 0;
    in.use_strips = true;
    in.verts = &verts;
    in.draws = &draws;
    in.draw_end = draws.size();
    in.bvh = &none;
    in.colors = &tree.time_of_day_colors;
    in.base_rgb = &base;
    add(in, "shrub");
  }
  MercStats ms;
  std::vector<Bg3MercModel> mercs;
  for (const auto& m : lev.merc_data.models)
    mercs.push_back(write_merc_model(o, lev.merc_data, m, (uint32_t)lev.textures.size(), &ms));
  if (report)
    printf("merc models=%u draws=%u batches=%u tris=%u verts_in=%u verts_out=%u eye_draws=%u "
           "mod_effects=%u blerc_effects=%u envmap_effects=%u\n",
           ms.models, ms.draws, ms.batches, ms.tris, ms.verts_in, ms.verts_out, ms.eye_draws,
           ms.mod_models, ms.blerc_effects, ms.envmap_models);
  Bg3WindSet wset{};
  if (wind_trees.size() > BG3_MAX_WIND_TREES) fail("more swaying-scenery trees than the port draws");
  wset.num_trees = (uint32_t)wind_trees.size();
  wset.trees = o.put_vec(wind_trees);
  uint32_t wst = wind_trees.empty() ? 0 : o.put(&wset, sizeof wset);
  Bg3Header* hp = (Bg3Header*)o.b.data();
  uint32_t mt = o.put_vec(mercs);
  uint32_t tt = o.put_vec(texs);
  uint32_t tr = o.put_vec(trees);
  o.align(16);
  hp = (Bg3Header*)o.b.data();
  hp->num_textures = (uint32_t)texs.size();
  hp->texture_table = tt;
  hp->num_trees = (uint32_t)trees.size();
  hp->tree_table = tr;
  hp->num_merc_models = (uint32_t)mercs.size();
  hp->merc_model_table = mt;
  hp->wind_table = wst;
  o.cut();
  const uint32_t front = o.pos();
  for (size_t i = 0; i < made.size(); i++) {
    const uint32_t at = o.put_vec(made[i].way[made[i].pick].data, 128);
    reinterpret_cast<Bg3Texture*>(o.b.data() + tt)[i].data = at;
  }
  o.cut();
  const uint32_t table = o.chunks.back(), num_chunks = (uint32_t)o.chunks.size() - 1;
  if (table != o.pos() || !num_chunks || num_chunks > BG3_MAX_CHUNKS) fail("chunks");
  o.b.insert(o.b.end(), (const uint8_t*)o.chunks.data(), (const uint8_t*)(o.chunks.data() + o.chunks.size()));
  hp = reinterpret_cast<Bg3Header*>(o.b.data());
  hp->front_size = front;
  hp->num_chunks = num_chunks;
  hp->chunk_table = table;
  hp->file_size = o.pos();
  if (report)
    printf("level=%s textures=%zu texture_bytes=%llu trees=%zu file_bytes=%u\n", name.c_str(),
           texs.size(), (unsigned long long)tex_bytes, trees.size(), o.pos());
  return o.b;
}

tfrag3::Level load_fr3(const std::string& path) {
  FILE* f = fopen(path.c_str(), "rb");
  if (!f) fail("cannot open " + path);
  std::vector<uint8_t> data;
  uint8_t buf[1 << 16];
  size_t n;
  while ((n = fread(buf, 1, sizeof buf, f)) > 0) data.insert(data.end(), buf, buf + n);
  fclose(f);
  auto raw = compression::decompress_zstd(data.data(), data.size());
  Serializer ser(raw.data(), raw.size());
  tfrag3::Level lev;
  lev.serialize(ser);
  return lev;
}

int self_test();

int main(int argc, char** argv) {
  try {
    if (argc == 2 && !strcmp(argv[1], "--self-test")) return self_test();
    if (argc < 3) {
      fprintf(stderr, "usage: fr3_to_bg3 in.fr3 out.bg3 [--report] [--texture-bytes N] [--texture-psnr DB] | "
                      "in.fr3 --sizes | --self-test  (a .tlod beside in.fr3 is read unless --no-tlod)\n");
      return 2;
    }
    // for budget.py: what the level takes, with the game's own texels
    const bool sizes = !strcmp(argv[2], "--sizes");
    bool report = false, no_tlod = false;
    for (int i = 3; i < argc; i++) {
      if (!strcmp(argv[i], "--report")) report = true;
      else if (!strcmp(argv[i], "--no-tlod")) no_tlod = true;
      else if (!strcmp(argv[i], "--texture-psnr") && i + 1 < argc) g_texture_psnr = atof(argv[++i]);
      else if (!strcmp(argv[i], "--texture-bytes") && i + 1 < argc) g_texture_bytes = strtoull(argv[++i], nullptr, 10);
      else fail(std::string("unknown option ") + argv[i]);
    }
    std::string in = argv[1];
    std::string name = in.substr(in.find_last_of("/\\") + 1);
    name = name.substr(0, name.find('.'));
    auto lev = load_fr3(in);
    // the .tlod beside the .fr3 (tools/bg3/tie-lod.patch): every tie model kept
    const std::string tlod = in.substr(0, in.size() >= 4 && in.compare(in.size() - 4, 4, ".fr3") == 0 ? in.size() - 4 : in.size()) + ".tlod";
    if (FILE* tf = no_tlod ? nullptr : fopen(tlod.c_str(), "rb")) {
      std::vector<uint8_t> bytes;
      uint8_t tb[1 << 16];
      size_t tn;
      while ((tn = fread(tb, 1, sizeof tb, tf)) > 0) bytes.insert(bytes.end(), tb, tb + tn);
      fclose(tf);
      g_tie_lod = parse_tie_lod(bytes);
      if (report) printf("tie levels of detail: %s, %zu trees\n", tlod.c_str(), g_tie_lod.size());
    }
    const int tie_geos = g_tie_lod.empty() ? 1 : tfrag3::TIE_GEOS;
    auto out = convert_level(lev, lev.level_name.empty() ? name : lev.level_name, report, tie_geos);
    if (sizes) {
      const Bg3Header* h = bg3_header(out.data());
      uint64_t tex = 0, colours = 0;
      for (uint32_t i = 0; i < h->num_textures; i++) tex += (bg3_textures(out.data())[i].size + 127) & ~127u;
      for (uint32_t i = 0; i < h->num_trees; i++) {
        const Bg3Tree& t = bg3_trees(out.data())[i];
        for (uint32_t k = 0; k < t.num_segments; k++)
          colours += BG3_AT(out.data(), Bg3Segment, t.segments)[k].num_verts * 4u;
      }
      if (h->wind_table) {
        const Bg3WindSet* ws = BG3_AT(out.data(), Bg3WindSet, h->wind_table);
        for (uint32_t i = 0; i < ws->num_trees; i++)
          colours += BG3_AT(out.data(), Bg3WindTree, ws->trees)[i].num_verts * 4u;
      }
      g_texture_bytes = 0;  // and the least its textures can be brought to
      const auto small = convert_level(lev, lev.level_name.empty() ? name : lev.level_name, false, tie_geos);
      const uint64_t least = tex - (out.size() - small.size());
      printf("%s %llu %llu %llu %llu\n", h->level, (unsigned long long)(out.size() - tex),
             (unsigned long long)colours, (unsigned long long)tex, (unsigned long long)least);
      return 0;
    }
    FILE* f = fopen(argv[2], "wb");
    if (!f || fwrite(out.data(), 1, out.size(), f) != out.size()) fail("cannot write output");
    fclose(f);
    return 0;
  } catch (const std::exception& e) {
    fprintf(stderr, "fr3_to_bg3: %s\n", e.what());
    return 1;
  }
}
