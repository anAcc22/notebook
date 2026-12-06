#include "../templates/base_template.hpp"

// NOTE: anc[u] = {c, dist(u, c)} for every centroid c whose part
//       contained u, top level first, ending at {u, 0}; forests ok
struct CentroidDecomp {
  const V<V<int>> &adj;
  V<int> removed, size;
  V<V<ii>> anc;
  CentroidDecomp(const V<V<int>> &adj)
      : adj(adj), removed(S(adj)), size(S(adj)), anc(S(adj)) {
    F(u, 0, S(adj)) if (!removed[u]) build(u);
  }
  int calc_size(int u, int p) {
    size[u] = 1;
    for (int v : adj[u]) {
      if (v != p && !removed[v]) size[u] += calc_size(v, u);
    }
    return size[u];
  }
  int find_centroid(int u, int p, int total) {
    for (int v : adj[u]) {
      if (v != p && !removed[v] && 2 * size[v] > total)
        return find_centroid(v, u, total);
    }
    return u;
  }
  void add_dist(int u, int p, int c, int d) {
    anc[u].P({ c, d });
    for (int v : adj[u]) {
      if (v != p && !removed[v]) add_dist(v, u, c, d + 1);
    }
  }
  void build(int u) {
    int c = find_centroid(u, -1, calc_size(u, -1));
    add_dist(c, -1, c, 0), removed[c] = true;
    for (int v : adj[c])
      if (!removed[v]) build(v);
  }
};
