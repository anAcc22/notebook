#include "1d.cpp"

// NOTE: uses `Fenwick` from above; 0-indexed range add, range sum
template <typename T = ll>
struct RangeFenwick {
  Fenwick<T> b1, b2; // NOTE: b1 = diff array d, b2 = i * d[i]
  RangeFenwick(int n) : b1(n + 1), b2(n + 1) {}
  void add(int l, int r, T x) { // NOTE: inclusive [l, r]
    b1.add(l, x), b1.add(r + 1, -x);
    b2.add(l, x * l), b2.add(r + 1, -x * (r + 1));
  }
  T prefix(int r) { // NOTE: sum of [0, r)
    return b1.prefix(r) * r - b2.prefix(r);
  }
  T query(int l, int r) { // NOTE: inclusive [l, r]
    return prefix(r + 1) - prefix(l);
  }
};
