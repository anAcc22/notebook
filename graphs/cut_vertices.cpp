#include "../templates/base_template.hpp"

// NOTE: returns is_cut[u], works on forests
V<int> cut_vertices(const V<V<int>> &adj) {
  int n = S(adj), timer = 0;
  V<int> tin(n, -1), low(n), is_cut(n);
  auto dfs = [&](this auto &&dfs, int u, int p) -> void {
    tin[u] = low[u] = timer++;
    int children = 0;
    for (int v : adj[u]) {
      if (v == p) continue;
      if (tin[v] < 0) {
        dfs(v, u), ckmn(low[u], low[v]), children++;
        if (p != -1 && low[v] >= tin[u]) is_cut[u] = true;
      } else ckmn(low[u], tin[v]);
    }
    if (p == -1 && children > 1) is_cut[u] = true;
  };
  F(u, 0, n) if (tin[u] < 0) dfs(u, -1);
  return is_cut;
}
