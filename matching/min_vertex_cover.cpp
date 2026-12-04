#include "../templates/base_template.hpp"

// NOTE: same `edges` as hopcroft_karp, `match_l` from a MAXIMUM
// matching
//       returns {cover_l, cover_r}, |cover_l| + |cover_r| =
//       |matching|
pair<V<int>, V<int>> min_vertex_cover(int lsize, int rsize,
                                      const V<ii> &edges,
                                      const V<int> &match_l) {
  V<V<int>> adj(lsize);
  for (auto [u, v] : edges) adj[u].P(v);
  V<int> match_r(rsize, -1), seen_l(lsize), seen_r(rsize);
  F(u, 0, lsize) if (match_l[u] != -1) match_r[match_l[u]] = u;
  auto dfs
      = [&](this auto &&dfs, int u) -> void { // NOTE: u is left
    seen_l[u] = true;
    for (int v : adj[u]) {
      if (v == match_l[u] || seen_r[v])
        continue; // NOTE: L->R unmatched
      seen_r[v] = true;
      if (int w = match_r[v]; w != -1 && !seen_l[w]) dfs(w); // R->L
    }
  };
  F(u, 0, lsize) if (match_l[u] == -1) dfs(u);
  V<int> cover_l, cover_r;
  F(u, 0, lsize) if (!seen_l[u]) cover_l.P(u);
  F(v, 0, rsize) if (seen_r[v]) cover_r.P(v);
  return { cover_l, cover_r };
}
