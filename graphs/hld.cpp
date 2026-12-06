#include "../templates/base_template.hpp"

// NOTE: node u lives at position pos[u] of your segment tree;
//       subtree of u = positions [pos[u], pos[u] + size[u])
struct HLD {
  V<int> parent, depth, size, heavy, head, pos;
  HLD(const V<V<int>> &adj, int root = 0)
      : parent(S(adj), -1), depth(S(adj)), size(S(adj), 1),
        heavy(S(adj), -1), head(S(adj)), pos(S(adj)) {
    int timer = 0;
    dfs_size(adj, root), dfs_decompose(adj, root, root, timer);
  }
  void dfs_size(const V<V<int>> &adj, int u) {
    for (int v : adj[u]) {
      if (v == parent[u]) continue;
      parent[v] = u, depth[v] = depth[u] + 1;
      dfs_size(adj, v), size[u] += size[v];
      if (heavy[u] == -1 || size[v] > size[heavy[u]]) heavy[u] = v;
    }
  }
  void dfs_decompose(const V<V<int>> &adj, int u, int h,
                     int &timer) {
    head[u] = h, pos[u] = timer++;
    if (heavy[u] != -1) dfs_decompose(adj, heavy[u], h, timer);
    for (int v : adj[u]) {
      if (v != parent[u] && v != heavy[u])
        dfs_decompose(adj, v, v, timer);
    }
  }
  // NOTE: calls f(l, r) on O(log n) inclusive ranges covering the
  //       path u-v; skip_lca if values live on edges (at the child)
  void path(int u, int v, auto f, bool skip_lca = false) {
    for (; head[u] != head[v]; v = parent[head[v]]) {
      if (depth[head[u]] > depth[head[v]]) swap(u, v);
      f(pos[head[v]], pos[v]);
    }
    if (depth[u] > depth[v]) swap(u, v);
    if (pos[u] + skip_lca <= pos[v]) f(pos[u] + skip_lca, pos[v]);
  }
  int lca(int u, int v) {
    for (; head[u] != head[v]; v = parent[head[v]]) {
      if (depth[head[u]] > depth[head[v]]) swap(u, v);
    }
    return depth[u] < depth[v] ? u : v;
  }
};
