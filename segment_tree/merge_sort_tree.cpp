#include "../templates/base_template.hpp"

// NOTE: 0-indexed, static, O(n log n) memory, O(log^2 n) query
template <typename T>
struct MergeSortTree {
  int n;
  V<V<T>> tree; // NOTE: sorted values of each node's range
  MergeSortTree(const V<T> &a) : n(S(a)), tree(2 * n) {
    F(i, 0, n) tree[n + i] = { a[i] };
    H(i, n - 1, 1) {
      R::merge(tree[2 * i], tree[2 * i + 1],
               back_inserter(tree[i]));
    }
  }
  int count_le(int l, int r, T x) { // NOTE: #a[i] <= x in [l, r]
    int ans = 0;
    auto cnt = [&](int i) {
      return R::upper_bound(tree[i], x) - B(tree[i]);
    };
    for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
      if (l & 1) ans += cnt(l++);
      if (r & 1) ans += cnt(--r);
    }
    return ans;
  }
};
