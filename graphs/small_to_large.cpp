#include "../templates/base_template.hpp"

// NOTE: example: number of distinct colors in every subtree
V<int> distinct_colors(const V<V<int>> &adj, const V<int> &color,
                       int root = 0) {
  V<set<int>> sets(S(adj));
  V<int> ans(S(adj));
  auto dfs = [&](this auto &&dfs, int u, int p) -> void {
    sets[u].insert(color[u]);
    for (int v : adj[u]) {
      if (v == p) continue;
      dfs(v, u);
      if (S(sets[v]) > S(sets[u])) swap(sets[u], sets[v]); // O(1)
      sets[u].insert(A(sets[v])), sets[v].clear();
    }
    ans[u] = S(sets[u]);
  };
  dfs(root, -1);
  return ans;
}
