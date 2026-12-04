#include "../templates/base_template.hpp"

struct DSU { // NOTE: comps counts all n slots (incl. unused ones)
  int comps, largest = 1;
  V<int> parent; // NOTE: root iff negative, -parent[root] = size
  DSU(int n) : comps(n), parent(n, -1) {}
  int find(int x) {
    return parent[x] < 0 ? x : parent[x] = find(parent[x]);
  }
  int size(int x) { return -parent[find(x)]; }
  bool unite(int x, int y) { // NOTE: the larger root survives
    x = find(x), y = find(y);
    if (x == y) return false;
    if (parent[x] > parent[y]) swap(x, y);
    parent[x] += parent[y], parent[y] = x;
    comps--, ckmx(largest, -parent[x]);
    return true;
  }
};
