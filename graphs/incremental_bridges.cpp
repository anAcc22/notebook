#include "../dsu/dsu.cpp"

// NOTE: offline, `edges` lists every edge in the order it is added;
//       add(i) adds edges[i] and returns the number of bridges
struct IncrementalBridges {
  V<ii> edges;
  V<V<ii>> adj; // NOTE: spanning forest, {neighbour, edge id}
  V<int> parent, depth, head;
  V<int> child; // NOTE: lower end of forest edge i, else -1
  int bridges = 0;
  IncrementalBridges(int n, const V<ii> &edges)
      : edges(edges), adj(n), parent(n, -1), depth(n, -1), head(n),
        child(S(edges), -1) {
    DSU dsu(n);
    for (auto [i, e] : edges | Vs::enumerate) {
      auto [u, v] = e;
      if (dsu.unite(u, v)) adj[u].P({ v, i }), adj[v].P({ u, i });
    }
    R::iota(head, 0);
    F(u, 0, n) if (depth[u] < 0) depth[u] = 0, dfs(u);
  }
  void dfs(int u) {
    for (auto [v, id] : adj[u]) {
      if (child[id] >= 0) continue; // NOTE: the edge to the parent
      child[id] = v, parent[v] = u, depth[v] = depth[u] + 1, dfs(v);
    }
  }
  // NOTE: head[u] != u once the edge u-parent[u] is not a bridge
  int head_of(int u) {
    return head[u] == u ? u : head[u] = head_of(head[u]);
  }
  int add(int i) {
    if (child[i] >= 0) return ++bridges; // NOTE: a new forest edge
    int u = head_of(edges[i][0]), v = head_of(edges[i][1]);
    while (u != v) { // NOTE: kill the bridges on the cycle
      if (depth[u] < depth[v]) swap(u, v);
      bridges--, head[u] = parent[u], u = head_of(u);
    }
    return bridges;
  }
};
