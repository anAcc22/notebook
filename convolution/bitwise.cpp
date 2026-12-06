#include "../templates/proton_template.hpp"

void fwht_inplace(vector<ll>& P, ll md, bool inv) {
  for (ll len = 1; 2 * len <= P.size(); len <<= 1ll) {
    for (ll i = 0; i < P.size(); i += (len << 1ll)) {
      for (ll j = 0; j < len; j++) {
        ll& u = P[i + j], &v = P[i + len + j];
        tie(u, v) =
          (!inv ? pair<ll, ll>(mod_add(u, v, md), u) : pair<ll, ll>(v, mod_sub(u, v, md))); // OR
          // (!inv ? pair<ll, ll>(v, mod_add(u, v, md)) : pair<ll, ll>(mod_sub(v, u, md), u)); // AND
          // pair<ll, ll>(mod_add(u, v, md), mod_sub(u, v, md)); // XOR
      }
    }
  }
  // if(inv) { ll ninv = minv(P.size(), md); for(ll& v : P) v = (v * ninv) % md; } // XOR only
}