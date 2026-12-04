#include "../templates/base_template.hpp"

// NOTE: vertices of an Euler path from `src` using every edge once,
//       or {} if there is none (Hierholzer, O(n + m))
V<int> euler_path(int n, const V<ii> &edges, int src,
                  bool directed) {
  V<V<ii>> adj(n); // NOTE: {neighbour, edge id}
  V<int> deg(n);   // NOTE: undirected: degree, directed: out - in
  for (auto [i, e] : edges | Vs::enumerate) {
    auto [u, v] = e;
    adj[u].P({ v, i }), deg[u]++;
    if (directed) deg[v]--;
    else adj[v].P({ u, i }), deg[v]++;
  }
  int odd = 0;
  F(u, 0, n) {
    if (!directed) odd += u != src && deg[u] % 2;
    else if (abs(deg[u]) > 1 || (deg[u] == 1 && u != src))
      return {};
  }
  if (odd > 1) return {};
  V<int> used(S(edges)), path, stk{ src };
  while (S(stk)) {
    int u = stk.back();
    while (S(adj[u]) && used[adj[u].back()[1]]) adj[u].pop_back();
    if (S(adj[u])) {
      auto [v, id] = adj[u].back();
      used[id] = true, stk.P(v);
    } else path.P(u), stk.pop_back();
  }
  if (S(path) != S(edges) + 1) return {}; // NOTE: not connected
  R::reverse(path);
  return path;
}
