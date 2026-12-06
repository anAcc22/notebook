#include "../templates/proton_template.hpp"

vector<ll> poly_convolve_truncate(vector<ll> const& a, vector<ll> const& b, ll terms) {
  ll n = a.size(), m = b.size();
  ll asz = min(n, terms), bsz = min(m, terms); 
  vector<ll> ap(asz, 0ll);
  vector<ll> bp(bsz, 0ll);
  for(ll i = 0ll; i < asz; i++) ap[i] = a[i];
  for(ll i = 0ll; i < bsz; i++) bp[i] = b[i];
  vector<ll> res = poly_convolve(ap, bp);
  res.resize(terms);
  return res;
}
vector<ll> poly_truncate(const vector<ll>& a, ll terms) {
  vector<ll> res = a;
  res.resize(terms);
  return res;
}
// All TCs are O(n log n) unless stated otherwise
vector<ll> poly_inverse_series(const vector<ll>& a, ll terms) {
  vector<ll> q;
  q.push_back(minv(a[0ll], MOD));
  ll csize = 1ll;
  while(csize < terms) {
    csize <<= 1ll;
    vector<ll> right_prod = poly_convolve_truncate(a, q, csize);
    for(ll&v : right_prod) v = (MOD-v) % MOD;
    right_prod[0ll] = (2ll + right_prod[0ll]) % MOD;
    q = poly_convolve_truncate(q, right_prod, csize);
  }
  q.resize(terms);
  return q;
}
vector<ll> poly_derivative(const vector<ll>& a) {
  ll out_size = (ll)(a.size()) - 1ll;
  vector<ll> q(out_size, 0ll);
  for(ll i = 0ll; i < out_size; i++) {
    q[i] = ((i + 1ll) * a[i + 1ll]) % MOD;
  }
  return q;
}
vector<ll> poly_integral(const vector<ll>& a) {
  ll out_size = (ll)(a.size()) + 1ll;
  vector<ll> q(out_size, 0ll);
  for(ll i = 1ll; i < out_size; i++) {
    q[i] = (a[i - 1ll] * minv(i, MOD)) % MOD; // a[i]x^i -> i a[i]x^(i - 1) = q[i - 1ll]x^(i - 1ll)
  }
  return q;
}
vector<ll> poly_log(const vector<ll>& a, ll terms) {
  vector<ll> res = poly_integral(poly_convolve(poly_derivative(a), poly_inverse_series(a, terms)));
  res.resize(min((ll)res.size(), terms));
  return res;
}
// ! assumes that the first term of a is zero
vector<ll> poly_exponential(const vector<ll>& a, ll terms) {
  assert(a[0ll] == 0ll);
  vector<ll> q;
  q.push_back(1ll);
  ll csize = 1ll;
  while(csize < terms) {
    csize <<= 1ll;
    vector<ll> right_prod = poly_log(q, csize);
    ll right_prod_size = right_prod.size();
    for(ll i = 0ll; i < right_prod_size; i++) {
      right_prod[i] = (i < min(terms, (ll)a.size()) ? a[i] : 0ll) + MOD - right_prod[i];
      right_prod[i] %= MOD;
    }
    right_prod[0ll] = (1ll + right_prod[0ll]) % MOD;
    q = poly_convolve_truncate(q, right_prod, csize);
  }
  q.resize(terms);
  return q;
}