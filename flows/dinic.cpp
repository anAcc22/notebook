#include "../templates/base_template.hpp"

// NOTE: O(V^2 E), O(E sqrt(V)) on unit-capacity graphs
struct Dinic {
  struct Edge {
    int to;
    ll cap; // NOTE: residual capacity
  };
  V<Edge> edges; // NOTE: edges[id ^ 1] is the reverse of edges[id]
  V<V<int>> adj;
  V<int> level, ptr;
  Dinic(int n) : adj(n), level(n), ptr(n) {}
  int add_edge(int u, int v, ll cap) { // NOTE: returns the edge id
    adj[u].P(S(edges)), edges.P({ v, cap });
    adj[v].P(S(edges)), edges.P({ u, 0 });
    return S(edges) - 2;
  }
  ll flow_on(int id) { return edges[id ^ 1].cap; }
  bool bfs(int s, int t) {
    R::fill(level, -1), level[s] = 0;
    V<int> q{ s };
    F(i, 0, S(q)) for (int id : adj[q[i]]) {
      auto [v, cap] = edges[id];
      if (cap > 0 && level[v] < 0)
        level[v] = level[q[i]] + 1, q.P(v);
    }
    return level[t] >= 0;
  }
  ll dfs(int u, int t, ll pushed) {
    if (u == t) return pushed;
    for (int &i = ptr[u]; i < S(adj[u]); i++) {
      int id = adj[u][i];
      auto &[v, cap] = edges[id];
      if (cap <= 0 || level[v] != level[u] + 1) continue;
      if (ll got = dfs(v, t, min(pushed, cap))) {
        cap -= got, edges[id ^ 1].cap += got;
        return got;
      }
    }
    return 0;
  }
  ll max_flow(int s, int t) {
    ll flow = 0;
    while (bfs(s, t)) {
      R::fill(ptr, 0);
      while (ll got = dfs(s, t, OO)) flow += got;
    }
    return flow;
  }
  // NOTE: after max_flow, the source side of a minimum cut
  bool on_source_side(int u) { return level[u] >= 0; }
};
