#include "../templates/base_template.hpp"

// NOTE: a set of points in [0, n), counts points in a range. The
//       tree is 64x smaller than Fenwick's, for very tight limits
struct BitFenwick {
  V<int> tree; // NOTE: point count per block of 64, one-indexed
  V<ul> mask;  // NOTE: bit j of mask[b] = is point 64b + j set
  BitFenwick(int n) : tree(n / 64 + 2), mask(n / 64 + 1) {}
  void change(int i, bool on) { // NOTE: set or unset point i
    ul bit = 1ULL << (i % 64);
    if (bool(mask[i / 64] & bit) == on) return; // NOTE: no-op
    mask[i / 64] ^= bit;
    for (int b = i / 64 + 1; b < S(tree); b += lso(b)) {
      tree[b] += on ? 1 : -1;
    }
  }
  int prefix(int r) { // NOTE: points in [0, r)
    int sum = popcount(mask[r / 64] & ((1ULL << (r % 64)) - 1));
    for (int b = r / 64; b > 0; b -= lso(b)) sum += tree[b];
    return sum;
  }
  int query(int l, int r) { // NOTE: inclusive [l, r]
    return prefix(r + 1) - prefix(l);
  }
};
