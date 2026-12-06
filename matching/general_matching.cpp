#include "../templates/base_template.hpp"

// NOTE: Edmonds' blossom on any undirected graph, O(V^3);
//       returns match[u] = partner of u, or -1 if unmatched
V<int> general_matching(const V<V<int>> &adj) {
  int n = S(adj);
  V<int> match(n, -1), parent(n), base(n), q;
  V<bool> used(n), blossom(n);
  auto lca = [&](int a, int b) { // NOTE: of two even vertices
    V<bool> seen(n);
    while (true) {
      a = base[a], seen[a] = true;
      if (match[a] == -1) break;
      a = parent[match[a]];
    }
    while (!seen[base[b]]) b = parent[match[base[b]]];
    return base[b];
  };
  auto mark_path = [&](int v, int b, int child) {
    while (base[v] != b) {
      blossom[base[v]] = blossom[base[match[v]]] = true;
      parent[v] = child, child = match[v], v = parent[match[v]];
    }
  };
  auto find_path =
      [&](int root) { // NOTE: end of an augmenting path
        R::fill(used, false), R::fill(parent, -1), R::iota(base, 0);
        used[root] = true, q = { root };
        F(i, 0, S(q)) {
          int v = q[i];
          for (int to : adj[v]) {
            if (base[v] == base[to] || match[v] == to) continue;
            if (to == root
                || (match[to] != -1 && parent[match[to]] != -1)) {
              int b = lca(v,
                          to); // NOTE: odd cycle found, contract it
              R::fill(blossom, false);
              mark_path(v, b, to), mark_path(to, b, v);
              F(j, 0, n) if (blossom[base[j]]) {
                base[j] = b;
                if (!used[j]) used[j] = true, q.P(j);
              }
            } else if (parent[to] == -1) {
              parent[to] = v;
              if (match[to] == -1) return to;
              used[match[to]] = true, q.P(match[to]);
            }
          }
        }
        return -1;
      };
  F(u, 0, n) if (match[u] == -1) {
    for (int v = find_path(u); v != -1;) { // NOTE: flip the path
      int pv = parent[v], next = match[pv];
      match[v] = pv, match[pv] = v, v = next;
    }
  }
  return match;
}
