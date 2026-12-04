#include "../templates/base_template.hpp"

// NOTE: same input/output as hopcroft_karp, O(V E)
V<int> kuhn(int lsize, int rsize, const V<ii> &edges) {
  V<V<int>> adj(lsize);
  for (auto [u, v] : edges) adj[u].P(v);
  V<int> match_l(lsize, -1), match_r(rsize, -1), seen;
  auto dfs = [&](this auto &&dfs, int u) -> bool {
    for (int v : adj[u]) {
      if (seen[v]) continue;
      seen[v] = true;
      if (match_r[v] == -1 || dfs(match_r[v])) {
        match_l[u] = v, match_r[v] = u;
        return true;
      }
    }
    return false;
  };
  F(u, 0, lsize) seen.assign(rsize, false), dfs(u);
  return match_l;
}
