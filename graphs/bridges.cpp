#include "../templates/base_template.hpp"

// NOTE: returns the ids of all bridges, handles multi-edges/forests
V<int> bridges(int n, const V<ii> &edges) {
  V<V<ii>> adj(n); // NOTE: {neighbour, edge id}
  for (auto [i, e] : edges | Vs::enumerate) {
    adj[e[0]].P({ e[1], i }), adj[e[1]].P({ e[0], i });
  }
  V<int> tin(n, -1), low(n), res;
  int timer = 0;
  auto dfs = [&](this auto &&dfs, int u, int parent_edge) -> void {
    tin[u] = low[u] = timer++;
    for (auto [v, id] : adj[u]) {
      if (id == parent_edge) continue;
      if (tin[v] < 0) {
        dfs(v, id), ckmn(low[u], low[v]);
        if (low[v] > tin[u]) res.P(id);
      } else ckmn(low[u], tin[v]);
    }
  };
  F(u, 0, n) if (tin[u] < 0) dfs(u, -1);
  return res;
}
