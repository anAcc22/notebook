#include "../templates/base_template.hpp"

ll ntt_pow(ll b, ll p, ll m) {
  ll ans = 1;
  for (b %= m; p; p /= 2, b = b * b % m)
    if (p & 1) ans = ans * b % m;
  return ans;
}
// NOTE: MOD = c 2^k + 1 with primitive root 3, e.g. 998244353,
//       1004535809, 469762049 (lengths up to 2^23, 2^21, 2^26)
template <ll MOD>
void ntt(V<ll> &a) {
  int n = S(a), lg = __lg(n);
  static V<ll> rt(2, 1);
  for (static int k = 2, s = 2; k < n; k *= 2, s++) {
    rt.resize(n);
    ll z[] = { 1, ntt_pow(3, (MOD - 1) >> s, MOD) };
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
// NOTE: a * b mod MOD (entries are reduced mod MOD first)
template <ll MOD = 998'244'353>
V<ll> conv(const V<ll> &a, const V<ll> &b) {
  if (a.empty() || b.empty()) return {};
  int s = S(a) + S(b) - 1, n = 1 << (__lg(s) + 1);
  ll inv = ntt_pow(n, MOD - 2, MOD);
  V<ll> left(a), right(b), out(n);
  for (ll &x : left) x = (x % MOD + MOD) % MOD;
  for (ll &x : right) x = (x % MOD + MOD) % MOD;
  left.resize(n), right.resize(n);
  ntt<MOD>(left), ntt<MOD>(right);
  F(i, 0, n) {
    out[-i & (n - 1)] = left[i] * right[i] % MOD * inv % MOD;
  }
  ntt<MOD>(out);
  return { B(out), B(out) + s };
}
// NOTE: a * b mod any m, by 3 primes + CRT (Garner). Entries >= 0,
//       and each true coefficient must be < 4.6e26. The default m
//       gives exact results, as long as they fit in ll
V<ll> conv_any(const V<ll> &a, const V<ll> &b, ll m = LLONG_MAX) {
  constexpr ll P1 = 998'244'353, P2 = 1'004'535'809;
  constexpr ll P3 = 469'762'049;
  auto c1 = conv<P1>(a, b), c2 = conv<P2>(a, b);
  auto c3 = conv<P3>(a, b);
  ll inv1 = ntt_pow(P1, P2 - 2, P2);
  ll inv12 = ntt_pow(P1 * P2 % P3, P3 - 2, P3);
  V<ll> res(S(c1));
  F(i, 0, S(c1)) {
    ll k2 = (c2[i] - c1[i] + P2) % P2 * inv1 % P2;
    __int128 x = c1[i] + (__int128)P1 * k2; // NOTE: x mod P1 P2
    ll k3 = (c3[i] - ll(x % P3) + P3) % P3 * inv12 % P3;
    res[i] = (x + (__int128)P1 * P2 * k3) % m;
  }
  return res;
}
