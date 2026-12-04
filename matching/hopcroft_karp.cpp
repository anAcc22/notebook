#include "../templates/base_template.hpp"

// NOTE: 0-indexed edges (u, v) with u < lsize and v < rsize;
//       returns match_l[u] (-1 if unmatched), O(E sqrt(V))
V<int> hopcroft_karp(int lsize, int rsize, V<ii> edges) {
  R::shuffle(edges, gen);
  V<int> start(lsize + 1), to(S(edges));
  for (auto [u, v] : edges) start[u]++;
  partial_sum(A(start), B(start));
  for (auto [u, v] : edges) to[--start[u]] = v;
  V<int> match_l(lsize, -1), match_r(rsize, -1), root, prv,
      q(lsize);
  while (true) {
    root.assign(lsize, -1), prv.assign(lsize, -1);
    int t = 0, found = false;
    F(i, 0, lsize)
    if (match_l[i] == -1) q[t++] = root[i] = prv[i] = i;
    F(i, 0, t) {
      int x = q[i];
      if (match_l[root[x]] != -1) continue;
      F(j, start[x], start[x + 1]) {
        int y = to[j];
        if (match_r[y] == -1) {
          while (y != -1)
            match_r[y] = x, swap(match_l[x], y), x = prv[x];
          found = true;
          break;
        }
        if (prv[match_r[y]] == -1) {
          y = match_r[y], q[t++] = y, prv[y] = x, root[y] = root[x];
        }
      }
    }
    if (!found) break;
  }
  return match_l;
}
