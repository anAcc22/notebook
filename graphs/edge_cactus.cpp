#include "../templates/base_template.hpp"

// NOTE: every edge lies on at most one cycle (no self-loops);
//       returns the edge ids of every cycle
V<V<int>> cactus_cycles(int n, const V<ii> &edges) {
  V<V<ii>> adj(n); // NOTE: {neighbour, edge id}
  for (auto [i, e] : edges | Vs::enumerate) {
    adj[e[0]].P({ e[1], i }), adj[e[1]].P({ e[0], i });
  }
  V<int> depth(n, -1), parent(n, -1), up_edge(n, -1);
  V<V<int>> cycles;
  auto dfs = [&](this auto &&dfs, int u) -> void {
    for (auto [v, id] : adj[u]) {
      if (id == up_edge[u]) continue;
      if (depth[v] < 0) {
        parent[v] = u, up_edge[v] = id, depth[v] = depth[u] + 1;
        dfs(v);
      } else if (depth[v] < depth[u]) { // NOTE: back edge (up)
        V<int> cycle{ int(id) };
        for (int x = u; x != v; x = parent[x]) cycle.P(up_edge[x]);
        cycles.P(cycle);
      }
    }
  };
  F(u, 0, n) if (depth[u] < 0) depth[u] = 0, dfs(u);
  return cycles;
}
