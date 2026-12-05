#include "../templates/base_template.hpp"

// NOTE: nodes 0..n-1 are the vertices, nodes n.. are the blocks.
//       Each block is joined to every vertex in it. Isolated
//       vertices get no block. A bridge u-v is the block {u, v}.
V<V<int>> block_cut_tree(const V<V<int>> &adj) {
  int n = S(adj), timer = 0;
  V<int> tin(n, -1), low(n), stk;
  V<V<int>> tree(n);
  auto join = [&](int b, int x) { tree[b].P(x), tree[x].P(b); };
  auto dfs = [&](this auto &&dfs, int u, int p) -> void {
    tin[u] = low[u] = timer++, stk.P(u);
    for (int v : adj[u]) {
      if (v == p) continue;
      if (tin[v] != -1) low[u] = min(low[u], tin[v]);
      else {
        dfs(v, u), low[u] = min(low[u], low[v]);
        if (low[v] < tin[u]) continue;
        // NOTE: v's subtree can't go above u, so u closes a block
        int b = S(tree), x;
        tree.emplace_back(), join(b, u);
        do x = stk.back(), stk.pop_back(), join(b, x);
        while (x != v);
      }
    }
  };
  F(u, 0, n) if (tin[u] == -1) dfs(u, -1);
  return tree;
}
