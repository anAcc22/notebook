#include "../templates/base_template.hpp"

// NOTE: min of the added lines at x, x in xs (sorted, distinct).
//       For max, add {-m, -b} and negate the answer. O(log n) per
//       query and per whole line, O(log^2 n) per segment
struct LiChao {
  struct Line {
    ll m, b;
    ll at(ll x) { return m * x + b; }
  };
  V<ll> xs;
  V<Line>
      tree; // NOTE: each node keeps the line that wins at its mid
  LiChao(const V<ll> &xs) : xs(xs), tree(4 * S(xs), { 0, OO }) {}
  void push(int i, int tl, int tr, Line line) {
    int tm = midpoint(tl, tr);
    bool left = line.at(xs[tl]) < tree[i].at(xs[tl]);
    bool mid = line.at(xs[tm]) < tree[i].at(xs[tm]);
    if (mid) swap(tree[i], line);
    if (tl == tr) return;
    // NOTE: the loser can only win on one side of mid
    if (left != mid) push(2 * i, tl, tm, line);
    else push(2 * i + 1, tm + 1, tr, line);
  }
  void add(int i, int tl, int tr, int l, int r, Line line) {
    if (r < tl || tr < l) return;
    if (l <= tl && tr <= r) return push(i, tl, tr, line);
    int tm = midpoint(tl, tr);
    add(2 * i, tl, tm, l, r, line);
    add(2 * i + 1, tm + 1, tr, l, r, line);
  }
  // NOTE: adds y = m x + b, only for x in [lo, hi]
  void add(ll m, ll b, ll lo = -OO, ll hi = OO) {
    int l = R::lower_bound(xs, lo) - B(xs);
    int r = R::upper_bound(xs, hi) - B(xs) - 1;
    if (l <= r) add(1, 0, S(xs) - 1, l, r, { m, b });
  }
  ll query(ll x) { // NOTE: x must be in xs, OO if no line covers x
    int pos = R::lower_bound(xs, x) - B(xs);
    int i = 1, tl = 0, tr = S(xs) - 1;
    ll res = OO;
    while (true) {
      res = min(res, tree[i].at(x));
      if (tl == tr) return res;
      int tm = midpoint(tl, tr);
      if (pos <= tm) i = 2 * i, tr = tm;
      else i = 2 * i + 1, tl = tm + 1;
    }
  }
};
