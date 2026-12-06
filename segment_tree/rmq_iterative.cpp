#include "../templates/base_template.hpp"

// NOTE: 0-indexed, point assign, inclusive range query, O(log n);
//       n is padded to a power of 2 so `first` can walk down
template <typename T>
struct SegTree {
  // WARN: rmb to tweak both, ID must be the identity of `op`
  static constexpr T ID = numeric_limits<T>::max();
  static T op(T x, T y) { return min(x, y); }
  int n;
  V<T> tree;
  SegTree(const V<T> &a) : n(bit_ceil(a.size())), tree(2 * n, ID) {
    R::copy(a, B(tree) + n);
    H(i, n - 1, 1) tree[i] = op(tree[2 * i], tree[2 * i + 1]);
  }
  void update(int i, T val) {
    for (tree[i += n] = val; i /= 2;) {
      tree[i] = op(tree[2 * i], tree[2 * i + 1]);
    }
  }
  T query(int l, int r) {    // NOTE: inclusive [l, r]
    T left = ID, right = ID; // NOTE: `op` needn't commute
    for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
      if (l & 1) left = op(left, tree[l++]);
      if (r & 1) right = op(tree[--r], right);
    }
    return op(left, right);
  }
  int first(int i, int tl, int tr, int l, T &acc, auto &good) {
    if (tr < l) return -1;
    if (l <= tl && !good(op(acc, tree[i]))) {
      acc = op(acc, tree[i]); // NOTE: skip the whole node
      return -1;
    }
    if (tl == tr) return tl;
    int tm = midpoint(tl, tr);
    int res = first(2 * i, tl, tm, l, acc, good);
    if (res != -1) return res;
    return first(2 * i + 1, tm + 1, tr, l, acc, good);
  }
  // NOTE: min i >= l with good(op of [l, i]), or -1 if none. Once
  //       good is true it must stay true (e.g. sum >= k, max >= x)
  int first(int l, auto good) {
    T acc = ID;
    return first(1, 0, n - 1, l, acc, good);
  }
};
