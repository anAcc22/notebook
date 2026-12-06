#include "../templates/base_template.hpp"

// NOTE: 0-indexed API (for 1-indexed input, construct with n + 1)
template <typename T = ll>
struct Fenwick {
  V<T> tree; // NOTE: internally one-indexed
  Fenwick(int n) : tree(n + 1) {}
  void add(int i, T d) {
    for (i++; i < S(tree); i += lso(i)) tree[i] += d;
  }
  T prefix(int r) { // NOTE: sum of [0, r)
    T sum{};
    for (; r > 0; r -= lso(r)) sum += tree[r];
    return sum;
  }
  T query(int l, int r) { // NOTE: inclusive [l, r]
    return prefix(r + 1) - prefix(l);
  }
  // NOTE: min i with sum of [0, i] >= x (n if none), all a[i] >= 0
  int lower_bound(T x) {
    int pos = 0;
    for (int pw = bit_floor(tree.size()); pw; pw /= 2) {
      if (pos + pw < S(tree) && tree[pos + pw] < x) {
        pos += pw, x -= tree[pos];
      }
    }
    return pos;
  }
};
