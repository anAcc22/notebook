#include "scc.cpp"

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
