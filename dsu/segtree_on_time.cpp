#include "rollback_dsu.cpp"

// NOTE: times 0..times-1; add_edge(l, r, u, v): u-v lives in [l, r]
//       run(f) calls f(t) for every t in increasing order, while
//       `dsu` holds exactly the edges that exist at time t
struct SegTreeOnTime {
  int times;
  V<V<ii>> tree; // NOTE: edges stored at each node
  RollbackDSU dsu;
  SegTreeOnTime(int times, int n)
      : times(times), tree(4 * times), dsu(n) {}
  void add_edge(int i, int tl, int tr, int l, int r, ii e) {
    if (r < tl || tr < l) return;
    if (l <= tl && tr <= r) tree[i].P(e);
    else {
      int tm = midpoint(tl, tr);
      add_edge(2 * i, tl, tm, l, r, e);
      add_edge(2 * i + 1, tm + 1, tr, l, r, e);
    }
  }
  void run(int i, int tl, int tr, auto &f) {
    int snap = dsu.snapshot();
    for (auto [u, v] : tree[i]) dsu.unite(u, v);
    if (tl == tr) f(tl);
    else {
      int tm = midpoint(tl, tr);
      run(2 * i, tl, tm, f), run(2 * i + 1, tm + 1, tr, f);
    }
    dsu.rollback(snap);
  }
  void add_edge(int l, int r, int u, int v) {
    if (l <= r) add_edge(1, 0, times - 1, l, r, { u, v });
  }
  void run(auto f) { run(1, 0, times - 1, f); }
};
