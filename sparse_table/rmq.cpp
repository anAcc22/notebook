#include "../templates/base_template.hpp"

// NOTE: 0-indexed, O(1) query for idempotent ops (min, max, gcd, &,
// |)
template <typename T>
struct SparseTable {
  static T op(T x, T y) { return min(x, y); } // WARN: rmb to tweak
  V<V<T>> st; // NOTE: st[k][i] = op over [i, i + 2^k)
  SparseTable(const V<T> &a) : st{ a } {
    for (int k = 1; (1 << k) <= S(a); k++) {
      st.P(V<T>(S(a) - (1 << k) + 1));
      F(i, 0, S(st[k])) {
        st[k][i] = op(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
      }
    }
  }
  T query(int l, int r) { // NOTE: inclusive [l, r], needs l <= r
    int k = __lg(r - l + 1);
    return op(st[k][l], st[k][r - (1 << k) + 1]);
  }
};
