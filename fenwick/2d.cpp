#include "../templates/base_template.hpp"

// NOTE: 0-indexed API, point add and rectangle sum
template <typename T = ll>
struct Fenwick2D {
  V<V<T>> tree; // NOTE: internally one-indexed
  Fenwick2D(int h, int w) : tree(h + 1, V<T>(w + 1)) {}
  void add(int x, int y, T d) {
    for (int i = x + 1; i < S(tree); i += lso(i)) {
      for (int j = y + 1; j < S(tree[i]); j += lso(j)) {
        tree[i][j] += d;
      }
    }
  }
  T prefix(int x, int y) { // NOTE: sum of [0, x) x [0, y)
    T sum{};
    for (int i = x; i > 0; i -= lso(i)) {
      for (int j = y; j > 0; j -= lso(j)) sum += tree[i][j];
    }
    return sum;
  }
  // NOTE: sum over the rectangle with inclusive corners
  T query(int x1, int y1, int x2, int y2) {
    x2++, y2++;
    return prefix(x2, y2) - prefix(x1, y2) - prefix(x2, y1)
           + prefix(x1, y1);
  }
};
