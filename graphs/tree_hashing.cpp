#include "../templates/base_template.hpp"

// NOTE: rooted (AHU): equal ids <=> isomorphic, no collisions;
//       share `ids` across all trees you want to compare
int tree_id(const V<V<int>> &adj, int root, map<V<int>, int> &ids) {
  auto dfs = [&](this auto &&dfs, int u, int p) -> int {
    V<int> children;
    for (int v : adj[u])
      if (v != p) children.P(dfs(v, u));
    R::sort(children);
    return ids.try_emplace(children, S(ids)).first->second;
  };
  return dfs(root, -1);
}

// NOTE: one or two centroids of a 0-indexed tree
V<int> centroids(const V<V<int>> &adj) {
  int n = S(adj);
  V<int> size(n, 1), res;
  auto dfs = [&](this auto &&dfs, int u, int p) -> void {
    int biggest = 0;
    for (int v : adj[u]) {
      if (v != p)
        dfs(v, u), size[u] += size[v], ckmx(biggest, size[v]);
    }
    if (2 * max(biggest, n - size[u]) <= n) res.P(u);
  };
  dfs(0, -1);
  return res;
}

// NOTE: unrooted trees: equal <=> isomorphic
V<int> unrooted_id(const V<V<int>> &adj, map<V<int>, int> &ids) {
  V<int> res;
  for (int c : centroids(adj)) res.P(tree_id(adj, c, ids));
  R::sort(res);
  return res;
}
