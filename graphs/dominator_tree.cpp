#include "../templates/base_template.hpp"

// NOTE: idom[u] = last node before u that every src -> u path must
//       pass through; -1 for src and for nodes src can't reach.
//       Every src -> u path passes through u, idom[u],
//       idom[idom[u]], ..., src. O((n + m) log n)
V<int> dominators(const V<V<int>> &adj, int src) {
  int n = S(adj), cnt = 0;
  // NOTE: below, nodes are renamed to their dfs order 0..cnt-1
  V<int> tin(n, -1), order, par(n), sdom(n), idom(n);
  V<int> dsu(n), best(n);
  V<V<int>> rev(n), bucket(n);
  auto dfs = [&](this auto &&dfs, int u) -> void {
    tin[u] = cnt++, order.P(u);
    for (int v : adj[u]) {
      if (tin[v] == -1) dfs(v), par[tin[v]] = tin[u];
      rev[tin[v]].P(tin[u]);
    }
  };
  dfs(src);
  iota(A(sdom), 0), iota(A(dsu), 0), iota(A(best), 0);
  // NOTE: node with the min sdom on the dsu path up from u,
  //       not counting the root of that path
  auto find = [&](this auto &&find, int u, int d = 0) -> int {
    if (dsu[u] == u) return d ? -1 : u;
    int r = find(dsu[u], d + 1);
    if (r < 0) return u;
    if (sdom[best[dsu[u]]] < sdom[best[u]]) best[u] = best[dsu[u]];
    dsu[u] = r;
    return d ? r : best[u];
  };
  H(i, cnt - 1, 1) {
    for (int v : rev[i]) sdom[i] = min(sdom[i], sdom[find(v)]);
    bucket[sdom[i]].P(i), dsu[i] = par[i];
    for (int w : bucket[par[i]]) {
      int v = find(w);
      idom[w] = sdom[v] < sdom[w] ? v : par[i];
    }
    bucket[par[i]].clear();
  }
  F(i, 1, cnt) if (idom[i] != sdom[i]) idom[i] = idom[idom[i]];
  V<int> res(n, -1);
  F(i, 1, cnt) res[order[i]] = order[idom[i]];
  return res;
}
