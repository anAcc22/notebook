#include "../templates/base_template.hpp"

// NOTE: Kosaraju, comp[u] is numbered in topological order
V<int> scc(const V<V<int>> &adj) {
  int n = S(adj), c = 0;
  V<V<int>> radj(n);
  V<int> order, comp(n, -1), seen(n);
  F(u, 0, n) for (int v : adj[u]) radj[v].P(u);
  auto dfs1 = [&](this auto &&dfs1, int u) -> void {
    seen[u] = true;
    for (int v : adj[u])
      if (!seen[v]) dfs1(v);
    order.P(u);
  };
  auto dfs2 = [&](this auto &&dfs2, int u) -> void {
    comp[u] = c;
    for (int v : radj[u])
      if (comp[v] < 0) dfs2(v);
  };
  F(u, 0, n) if (!seen[u]) dfs1(u);
  for (int u : order | Vs::reverse)
    if (comp[u] < 0) dfs2(u), c++;
  return comp;
}
