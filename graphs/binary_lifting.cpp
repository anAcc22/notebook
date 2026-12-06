#include "../templates/base_template.hpp"

// NOTE: works on forests (lca of nodes in different trees is junk)
struct Lift {
  int h;
  V<int> depth;
  V<V<int>> up; // NOTE: up[k][u] = 2^k-th ancestor of u, -1 if none
  Lift(const V<V<int>> &adj)
      : h(__lg(max(S(adj), 1LL)) + 1), depth(S(adj), -1),
        up(h, V<int>(S(adj), -1)) {
    F(u, 0, S(adj)) if (depth[u] < 0) depth[u] = 0, dfs(adj, u, -1);
    F(k, 1, h) F(u, 0, S(adj)) {
      if (up[k - 1][u] != -1) up[k][u] = up[k - 1][up[k - 1][u]];
    }
  }
  void dfs(const V<V<int>> &adj, int u, int p) {
    up[0][u] = p;
    for (int v : adj[u]) {
      if (v != p) depth[v] = depth[u] + 1, dfs(adj, v, u);
    }
  }
  int kth(int u, int k) { // NOTE: k-th ancestor of u, -1 if none
    if (k > depth[u]) return -1;
    F(b, 0, h) if (Z(k, b)) u = up[b][u];
    return u;
  }
  int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    u = kth(u, depth[u] - depth[v]);
    if (u == v) return u;
    H(b, h - 1, 0) {
      if (up[b][u] != up[b][v]) u = up[b][u], v = up[b][v];
    }
    return up[0][u];
  }
  int dist(int u, int v) {
    return depth[u] + depth[v] - 2 * depth[lca(u, v)];
  }
};
