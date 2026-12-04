#include "../templates/base_template.hpp"

// NOTE: use T = Mint for arithmetic modulo MOD
template <typename T>
using Mat = V<V<T>>;
template <typename T>
Mat<T> operator*(const Mat<T> &a, const Mat<T> &b) {
  Mat<T> c(S(a), V<T>(S(b[0])));
  F(i, 0, S(a)) F(k, 0, S(b)) {
    F(j, 0, S(b[0])) c[i][j] += a[i][k] * b[k][j];
  }
  return c;
}
template <typename T>
Mat<T> mat_pow(Mat<T> a, ll p) { // NOTE: square `a`, O(n^3 log p)
  Mat<T> ans(S(a), V<T>(S(a)));
  F(i, 0, S(a)) ans[i][i] = 1;
  for (; p; p /= 2, a = a * a)
    if (p & 1) ans = ans * a;
  return ans;
}
