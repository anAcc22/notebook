#include "../templates/base_template.hpp"

// NOTE: call `unite` with non-decreasing `time`; no path
// compression
struct PersistentDSU {
  V<int> parent, size,
      since; // NOTE: since[x] = time x stopped being root
  PersistentDSU(int n) : parent(n), size(n, 1), since(n, oo) {
    R::iota(parent, 0);
  }
  int find(int x,
           int time) { // NOTE: root after all unites at <= time
    while (parent[x] != x && since[x] <= time) x = parent[x];
    return x;
  }
  bool connected(int x, int y, int time) {
    return find(x, time) == find(y, time);
  }
  bool unite(int x, int y, int time) {
    x = find(x, time), y = find(y, time);
    if (x == y) return false;
    if (size[x] < size[y]) swap(x, y);
    size[x] += size[y], parent[y] = x, since[y] = time;
    return true;
  }
};
