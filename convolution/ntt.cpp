#include "../templates/base_template.hpp"

constexpr ll MOD = 998'244'353, root = 62; // NOTE: MOD = c 2^k + 1
ll modpow(ll b, ll p) {
  ll ans = 1;
  for (; p; p /= 2, b = b * b % MOD)
    if (p & 1) ans = ans * b % MOD;
  return ans;
}
void ntt(V<ll> &a) {
  int n = S(a), lg = __lg(n);
  static V<ll> rt(2, 1);
  for (static int k = 2, s = 2; k < n; k *= 2, s++) {
    rt.resize(n);
    ll z[] = { 1, modpow(root, MOD >> s) };
    for (int i = k; i < 2 * k; i++)
      rt[i] = rt[i / 2] * z[i & 1] % MOD;
  }
  V<int> rev(n);
  F(i, 0, n) rev[i] = (rev[i / 2] | (i & 1) << lg) / 2;
  F(i, 0, n) if (i < rev[i]) swap(a[i], a[rev[i]]);
  for (int k = 1; k < n; k *= 2)
    for (int i = 0; i < n; i += 2 * k)
      for (int j = 0; j < k; j++) {
        ll z = rt[j + k] * a[i + j + k] % MOD, &ai = a[i + j];
        a[i + j + k] = ai - z + (z > ai ? MOD : 0);
        ai += (ai + z >= MOD ? z - MOD : z);
      }
}
// NOTE: entries must be in [0, MOD)
V<ll> conv(const V<ll> &a, const V<ll> &b) {
  if (a.empty() || b.empty()) return {};
  int s = S(a) + S(b) - 1, n = 1 << (__lg(s) + 1);
  ll inv = modpow(n, MOD - 2);
  V<ll> left(a), right(b), out(n);
  left.resize(n), right.resize(n);
  ntt(left), ntt(right);
  F(i, 0, n) {
    out[-i & (n - 1)] = left[i] * right[i] % MOD * inv % MOD;
  }
  ntt(out);
  return { B(out), B(out) + s };
}
