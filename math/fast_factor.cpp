#include "../templates/base_template.hpp"

ll modmul(ll a, ll b, ll m) { return (__int128)a * b % m; }
ll modpow(ll b, ll p, ll m) {
  ll ans = 1;
  for (b %= m; p; p /= 2, b = modmul(b, b, m)) {
    if (p & 1) ans = modmul(ans, b, m);
  }
  return ans;
}
// NOTE: deterministic Miller-Rabin, any 64-bit n
bool is_prime(ll n) {
  if (n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;
  ll A[] = { 2, 325, 9375, 28178, 450775, 9780504, 1795265022 },
     s = __builtin_ctzll(n - 1), d = n >> s;
  for (ll a : A) {
    ll p = modpow(a % n, d, n), i = s;
    while (p != 1 && p != n - 1 && a % n && i--)
      p = modmul(p, p, n);
    if (p != n - 1 && i != s) return false;
  }
  return true;
}
ll rho(ll n) { // NOTE: returns a nontrivial divisor of composite n
  ll x = 0, y = 0, t = 30, prd = 2, i = 1, q;
  auto f = [&](ll x) { return modmul(x, x, n) + i; };
  while (t++ % 40 || gcd(prd, n) == 1) {
    if (x == y) x = ++i, y = f(x);
    if ((q = modmul(prd, max(x, y) - min(x, y), n))) prd = q;
    x = f(x), y = f(f(y));
  }
  return gcd(prd, n);
}
// NOTE: with multiplicity, ascending; factor(1) = {}
V<ll> factor(ll n) {
  if (n == 1) return {};
  if (is_prime(n)) return { n };
  ll d = rho(n);
  auto res = factor(d), other = factor(n / d);
  res.insert(E(res), A(other));
  R::sort(res);
  return res;
}
