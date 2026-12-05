#include "../templates/base_template.hpp"

// NOTE: shortest paths by SPFA, so costs may be negative as long as
//       there is no negative cycle. Same edge ids as Dinic
struct MCMF {
  struct Edge {
    int to;
    ll cap, cost; // NOTE: cap is the residual capacity
  };
  V<Edge> edges; // NOTE: edges[id ^ 1] is the reverse of edges[id]
  V<V<int>> adj;
  MCMF(int n) : adj(n) {}
  int add_edge(int u, int v, ll cap, ll cost) {
    adj[u].P(S(edges)), edges.P({ v, cap, cost });
    adj[v].P(S(edges)), edges.P({ u, 0, -cost });
    return S(edges) - 2;
  }
  ll flow_on(int id) { return edges[id ^ 1].cap; }
  // NOTE: returns {flow, min cost} where flow = min(k, max flow)
  ii solve(int s, int t, ll k = OO) {
    ll flow = 0, cost = 0;
    while (flow < k) {
      V<ll> dist(S(adj), OO);
      V<int> in_q(S(adj)), into(S(adj)); // NOTE: edge id into v
      queue<int> q;
      q.push(s), dist[s] = 0;
      while (S(q)) {
        int u = q.front();
        q.pop(), in_q[u] = false;
        for (int id : adj[u]) {
          auto [v, cap, c] = edges[id];
          if (cap <= 0 || dist[u] + c >= dist[v]) continue;
          dist[v] = dist[u] + c, into[v] = id;
          if (!in_q[v]) in_q[v] = true, q.push(v);
        }
      }
      if (dist[t] == OO) break;
      ll push = k - flow;
      for (int v = t; v != s; v = edges[into[v] ^ 1].to)
        push = min(push, edges[into[v]].cap);
      for (int v = t; v != s; v = edges[into[v] ^ 1].to)
        edges[into[v]].cap -= push, edges[into[v] ^ 1].cap += push;
      flow += push, cost += push * dist[t];
    }
    return { flow, cost };
  }
};
