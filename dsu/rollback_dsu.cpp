#include "../templates/base_template.hpp"

// NOTE: no path compression (breaks rollback), find is O(log n)
struct RollbackDSU {
  int comps;
  V<int> parent; // NOTE: root iff negative, -parent[root] = size
  V<ii> history; // NOTE: {y, old parent[y]} per successful unite
  RollbackDSU(int n) : comps(n), parent(n, -1) {}
  int find(int x) {
    while (parent[x] >= 0) x = parent[x];
    return x;
  }
  int size(int x) { return -parent[find(x)]; }
  bool unite(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return false;
    if (parent[x] > parent[y]) swap(x, y);
    history.P({ y, parent[y] });
    parent[x] += parent[y], parent[y] = x, comps--;
    return true;
  }
  int snapshot() { return S(history); }
  void rollback(int snap) { // NOTE: undoes every unite after `snap`
    while (S(history) > snap) {
      auto [y, old] = history.back();
      history.pop_back();
      parent[parent[y]] -= old, parent[y] = old, comps++;
    }
  }
};
