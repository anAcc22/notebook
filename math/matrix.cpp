#include "mod.cpp"

using Mat = V<V<ll>>; // NOTE: entries mod MOD
Mat operator*(const Mat &a, const Mat &b) {
  Mat c(S(a), V<ll>(S(b[0])));
  F(i, 0, S(a)) F(k, 0, S(b)) {
    F(j, 0, S(b[0])) madd(c[i][j], a[i][k] * b[k][j]);
  }
  return c;
}
Mat mat_pow(Mat a, ll p) { // NOTE: square `a`, O(n^3 log p)
  Mat ans(S(a), V<ll>(S(a)));
  F(i, 0, S(a)) ans[i][i] = 1;
  for (; p; p /= 2, a = a * a)
    if (p & 1) ans = ans * a;
  return ans;
}
