#include "../templates/base_template.hpp"

// NOTE: Kosaraju, comp[u] is numbered in topological order
V<int> scc(const V<V<int>> &adj) {
  int n = S(adj), c = 0;
  V<V<int>> radj(n);
  V<int> order, comp(n, -1), seen(n);
  F(u, 0, n) for (int v : adj[u]) radj[v].P(u);
  auto dfs1 = [&](this auto &&dfs1, int u) -> void {
    seen[u] = true;
    for (int v : adj[u])
      if (!seen[v]) dfs1(v);
    order.P(u);
  };
  auto dfs2 = [&](this auto &&dfs2, int u) -> void {
    comp[u] = c;
    for (int v : radj[u])
      if (comp[v] < 0) dfs2(v);
  };
  F(u, 0, n) if (!seen[u]) dfs1(u);
  for (int u : order | Vs::reverse)
    if (comp[u] < 0) dfs2(u), c++;
  return comp;
}

// NOTE: node 2x + b of the implication graph means (x == b)
struct TwoSat {
  int n;
  V<V<int>> adj;
  TwoSat(int n) : n(n), adj(2 * n) {}
  void add_clause(int u, bool u_val, int v, bool v_val) {
    int a = 2 * u + u_val, b = 2 * v + v_val; // NOTE: (a) OR (b)
    adj[a ^ 1].P(b), adj[b ^ 1].P(a);
  }
  optional<V<int>> solve() {
    auto comp = scc(adj);
    V<int> val(n);
    F(x, 0, n) {
      if (comp[2 * x] == comp[2 * x + 1]) return nullopt;
      val[x] = comp[2 * x + 1] > comp[2 * x];
    }
    return val;
  }
};
