#include "../templates/base_template.hpp"

// NOTE: op over the node values on a path, O(log n) per query, no
//       updates; works on forests (u and v must be in the same
//       tree)
template <typename T>
struct ValueAncestor {
  // WARN: rmb to tweak both, ID must be the identity of `op`
  static constexpr T ID = numeric_limits<T>::max();
  static T op(T x, T y) { return min(x, y); }
  int h;
  V<int> depth;
  V<V<int>> up; // NOTE: up[k][u] = 2^k-th ancestor of u, -1 if none
  V<V<T>> agg;  // NOTE: agg[k][u] = op of u and its next 2^k - 1
                //       ancestors (fewer if the root comes first)
  ValueAncestor(const V<V<int>> &adj, const V<T> &val)
      : h(__lg(max(S(adj), 1LL)) + 1), depth(S(adj), -1),
        up(h, V<int>(S(adj), -1)), agg(h, val) {
    F(u, 0, S(adj)) if (depth[u] < 0) depth[u] = 0, dfs(adj, u, -1);
    F(k, 1, h) F(u, 0, S(adj)) {
      int mid = up[k - 1][u];
      if (mid == -1) agg[k][u] = agg[k - 1][u];
      else {
        agg[k][u] = op(agg[k - 1][u], agg[k - 1][mid]);
        up[k][u] = up[k - 1][mid];
      }
    }
  }
  void dfs(const V<V<int>> &adj, int u, int p) {
    up[0][u] = p;
    for (int v : adj[u]) {
      if (v != p) depth[v] = depth[u] + 1, dfs(adj, v, u);
    }
  }
  // NOTE: op over every node on the path u-v (both ends included)
  T query(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    T res = ID;
    int diff = depth[u] - depth[v];
    F(b, 0, h) if (Z(diff, b)) {
      res = op(res, agg[b][u]), u = up[b][u];
    }
    if (u == v) return op(res, agg[0][u]);
    H(b, h - 1, 0) if (up[b][u] != up[b][v]) {
      res = op(res, op(agg[b][u], agg[b][v]));
      u = up[b][u], v = up[b][v];
    }
    return op(res, op(op(agg[0][u], agg[0][v]), agg[0][up[0][u]]));
  }
};
