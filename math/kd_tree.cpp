#include "../templates/base_template.hpp"

// NOTE: points with D coordinates. nearest(q, skip) = min squared
//       distance from q to a tree point, ignoring index `skip`.
//       About O(log n) per query on random data, O(n) worst case
template <int D>
struct KDTree {
  using Pt = array<ll, D>;
  V<Pt> pts; // NOTE: reordered by build
  ll best;
  KDTree(const V<Pt> &p) : pts(p) { build(0, S(pts), 0); }
  void build(int l, int r, int depth) { // NOTE: [l, r)
    if (l >= r) return;
    int m = midpoint(l, r), axis = depth % D;
    nth_element(B(pts) + l, B(pts) + m, B(pts) + r,
                [&](Pt &a, Pt &b) { return a[axis] < b[axis]; });
    build(l, m, depth + 1), build(m + 1, r, depth + 1);
  }
  void search(int l, int r, int depth, const Pt &q, int skip) {
    if (l >= r) return;
    int m = midpoint(l, r), axis = depth % D;
    if (m != skip) {
      ll d = 0;
      F(k, 0, D) d += (q[k] - pts[m][k]) * (q[k] - pts[m][k]);
      ckmn(best, d);
    }
    ll gap = q[axis] - pts[m][axis];
    int nl = l, nr = m, fl = m + 1, fr = r; // NOTE: near, far side
    if (gap > 0) swap(nl, fl), swap(nr, fr);
    search(nl, nr, depth + 1, q, skip);
    if (gap * gap < best) search(fl, fr, depth + 1, q, skip);
  }
  ll nearest(const Pt &q, int skip = -1) {
    best = OO, search(0, S(pts), 0, q, skip);
    return best;
  }
};
