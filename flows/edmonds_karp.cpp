#include "../templates/base_template.hpp"

// NOTE: O(V^3 E), for small dense graphs; add an edge u -> v with
//       cap[u][v] += c, cap[u][v] is the RESIDUAL capacity
//       afterwards
struct EdmondsKarp {
  int n;
  V<V<ll>> cap;
  V<int>
      parent; // NOTE: after max_flow, >= 0 iff on the source side
  EdmondsKarp(int n) : n(n), cap(n, V<ll>(n)) {}
  ll max_flow(int s, int t) {
    for (ll flow = 0;;) {
      parent.assign(n, -1), parent[s] = s;
      V<int> q{ s };
      F(i, 0, S(q)) F(v, 0, n) {
        if (parent[v] < 0 && cap[q[i]][v] > 0)
          parent[v] = q[i], q.P(v);
      }
      if (parent[t] < 0) return flow;
      ll add = OO;
      for (int v = t; v != s; v = parent[v])
        ckmn(add, cap[parent[v]][v]);
      for (int v = t; v != s; v = parent[v]) {
        cap[parent[v]][v] -= add, cap[v][parent[v]] += add;
      }
      flow += add;
    }
  }
};
