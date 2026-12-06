#include "../templates/base_template.hpp"

// NOTE: unweighted tree containing `root`; returns {diameter, ecc}
//       where ecc[u] = distance from u to the furthest node
pair<int, V<int>> diameter(const V<V<int>> &adj, int root = 0) {
  int n = S(adj);
  auto dist_from = [&](int src) { // NOTE: BFS, -1 if unreachable
    V<int> d(n, -1), q{ src };
    d[src] = 0;
    F(i, 0, S(q)) for (int v : adj[q[i]]) {
      if (d[v] < 0) d[v] = d[q[i]] + 1, q.P(v);
    }
    return d;
  };
  auto d0 = dist_from(root);
  auto du = dist_from(R::max_element(d0) - B(d0));
  auto dv = dist_from(R::max_element(du) - B(du));
  V<int> ecc(n);
  F(u, 0, n) ecc[u] = max(du[u], dv[u]);
  return { R::max(du), ecc };
}
