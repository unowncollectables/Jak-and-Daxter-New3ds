// ETC1 block encoder for the BG3 converter (host only). Written from the
// ETC1 definition; the 64-bit block and the 8x8 tile order are the PICA's,
// as Azahar's texture_decode.cpp reads them:
//   bits  0-15 modifier size per texel, 16-31 modifier sign per texel,
//   bit  32 flip, 33 differential, 34-36 table of half 2, 37-39 table of
//   half 1, 40-63 the base colours; texel number = 4 * x + y.
// self_test.cpp decodes every block with that reading and compares.
#pragma once
#include <algorithm>
#include <cstdint>
#include <cstring>

namespace etc1 {
constexpr int kTable[8][2] = {{2, 8}, {5, 17}, {9, 29}, {13, 42}, {18, 60}, {24, 80}, {33, 106}, {47, 183}};

struct Cand {
  uint8_t c[3];   // base colour as stored (4 or 5 bits a channel)
  uint8_t table;
  uint32_t err;
};
constexpr int kCands = 24;

inline int widen(int v, bool five) {
  return five ? (v << 3) | (v >> 2) : (v << 4) | v;
}

// Error of one half (8 texels) with a base colour, over the best table.
// weight 0 = a clear texel: its colour is never seen.
inline void half_fit(const uint8_t (*px)[3], const uint8_t* weight, const int* half, bool five, Cand* cand) {
  int base[3];
  for (int i = 0; i < 3; i++) base[i] = widen(cand->c[i], five);
  cand->err = UINT32_MAX;
  for (int t = 0; t < 8; t++) {
    uint32_t sum = 0;
    for (int k = 0; k < 8 && sum < cand->err; k++) {
      const int n = half[k];
      if (!weight[n]) continue;
      uint32_t best = UINT32_MAX;
      for (int m = 0; m < 4; m++) {
        const int d = (m & 2) ? -kTable[t][m & 1] : kTable[t][m & 1];
        uint32_t e = 0;
        for (int i = 0; i < 3; i++) {
          const int v = std::clamp(base[i] + d, 0, 255) - px[n][i];
          e += (uint32_t)(v * v);
        }
        best = std::min(best, e);
      }
      sum += best;
    }
    if (sum < cand->err) {
      cand->err = sum;
      cand->table = (uint8_t)t;
    }
  }
}

inline void half_cands(const uint8_t (*px)[3], const uint8_t* weight, const int* half, bool five, Cand* out) {
  int sum[3] = {0, 0, 0}, n = 0;
  for (int k = 0; k < 8; k++)
    if (weight[half[k]]) {
      n++;
      for (int i = 0; i < 3; i++) sum[i] += px[half[k]][i];
    }
  const int top = five ? 31 : 15;
  for (int c = 0; c < kCands; c++) {
    for (int i = 0; i < 3; i++) {
      const double v = n ? (double)sum[i] / n * top / 255.0 : 0.0;
      out[c].c[i] = (uint8_t)std::clamp((int)v + ((c >> i) & 1) + (c / 8) - 1, 0, top);
    }
    half_fit(px, weight, half, five, out + c);
  }
}

// Encodes 16 texels (index 4 * x + y). Returns the squared error over the
// weighted texels.
inline uint32_t encode(const uint8_t (*px)[3], const uint8_t* weight, uint64_t* block) {
  uint32_t best = UINT32_MAX;
  int best_flip = 0, best_diff = 0;
  Cand a{}, b{};
  for (int flip = 0; flip < 2; flip++) {
    int half[2][8], at[2] = {0, 0};
    for (int x = 0; x < 4; x++)
      for (int y = 0; y < 4; y++) {
        const int h = (flip ? y : x) >= 2;
        half[h][at[h]++] = 4 * x + y;
      }
    Cand ca[kCands], cb[kCands];
    for (int five = 0; five < 2; five++) {
      half_cands(px, weight, half[0], five, ca);
      half_cands(px, weight, half[1], five, cb);
      for (const Cand& p : ca)
        for (const Cand& q : cb) {
          if (p.err + q.err >= best) continue;
          if (five) {
            bool ok = true;
            for (int i = 0; i < 3; i++) {
              const int d = (int)q.c[i] - (int)p.c[i];
              ok &= d >= -4 && d <= 3;
            }
            if (!ok) continue;
          }
          best = p.err + q.err;
          best_flip = flip;
          best_diff = five;
          a = p;
          b = q;
        }
    }
  }
  uint64_t w = (uint64_t)best_flip << 32 | (uint64_t)best_diff << 33 | (uint64_t)b.table << 34 |
               (uint64_t)a.table << 37;
  for (int i = 0; i < 3; i++) {
    const int shift = 56 - 8 * i;  // red highest
    const uint64_t byte = best_diff ? (uint64_t)(a.c[i] << 3 | ((b.c[i] - a.c[i]) & 7))
                                    : (uint64_t)(a.c[i] << 4 | b.c[i]);
    w |= (byte & 0xff) << shift;
  }
  for (int x = 0; x < 4; x++)
    for (int y = 0; y < 4; y++) {
      const int n = 4 * x + y;
      const Cand& h = (best_flip ? y : x) >= 2 ? b : a;
      uint32_t be = UINT32_MAX;
      int bm = 0;
      for (int m = 0; m < 4; m++) {
        const int d = (m & 2) ? -kTable[h.table][m & 1] : kTable[h.table][m & 1];
        uint32_t e = 0;
        for (int i = 0; i < 3; i++) {
          const int v = std::clamp(widen(h.c[i], best_diff) + d, 0, 255) - px[n][i];
          e += (uint32_t)(v * v);
        }
        if (e < be) {
          be = e;
          bm = m;
        }
      }
      w |= (uint64_t)(bm & 1) << n | (uint64_t)(bm >> 1) << (16 + n);
    }
  *block = w;
  return best;
}
}  // namespace etc1
