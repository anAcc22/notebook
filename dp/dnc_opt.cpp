#include "../templates/base_template.hpp"

// NOTE: split [0, n) into k non-empty parts, minimizing the sum of
//       cost(l, r) over the parts [l, r). O(k n log n) calls to
//       cost. Needs opt(j) <= opt(j + 1), see the text
ll dnc_opt(int n, int k, auto cost) {
  V<ll> prv(n + 1, OO), cur(n + 1, OO);
  prv[0] = 0;
  // NOTE: fill cur[l..r], knowing their best p is in [lo, hi]
  auto solve = [&](this auto &&self, int l, int r, int lo, int hi) {
    if (l > r) return;
    int m = midpoint(l, r), best = lo;
    cur[m] = OO;
    G(p, lo, min(m - 1, hi)) { // NOTE: the last part is [p, m)
      if (prv[p] == OO) continue;
      if (ckmn(cur[m], prv[p] + cost(p, m))) best = p;
    }
    self(l, m - 1, lo, best), self(m + 1, r, best, hi);
  };
  F(part, 0, k) cur[0] = OO, solve(1, n, 0, n - 1), swap(prv, cur);
  return prv[n];
}
