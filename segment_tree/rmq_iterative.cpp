#include "../templates/base_template.hpp"

// NOTE: 0-indexed, point assign, inclusive range query, O(log n)
template <typename T>
struct SegTree {
  // WARN: rmb to tweak both, ID must be the identity of `op`
  static constexpr T ID = numeric_limits<T>::max();
  static T op(T x, T y) { return min(x, y); }
  int n;
  V<T> tree;
  SegTree(const V<T> &a) : n(S(a)), tree(2 * n, ID) {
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
};
