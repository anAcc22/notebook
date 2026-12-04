#include "../templates/base_template.hpp"

// NOTE: leaves are 0..n-1; every successful `unite` creates a new
// node
//       (with the edge weight) whose children are the two old roots
struct KRT {
  V<int> top;   // NOTE: dsu over KRT nodes, top[x] == x => root
  V<ll> weight; // NOTE: weight of the edge that created the node
  V<V<int>> child;
  KRT(int n) : top(n), weight(n), child(n) { R::iota(top, 0); }
  int find(int x) {
    return top[x] == x ? x : top[x] = find(top[x]);
  }
  bool unite(int x, int y, ll w) {
    x = find(x), y = find(y);
    if (x == y) return false;
    int k = S(top);
    top[x] = top[y] = k;
    top.P(k), weight.P(w), child.P({ x, y });
    return true;
  }
};
