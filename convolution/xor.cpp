#include "../templates/proton_template.hpp"

void fwht_inplace(vector<ll>& P, ll md, bool inverse) {
  for (ll len = 1; 2 * len <= P.size(); len <<= 1ll) {
    for (ll i = 0; i < P.size(); i += (len << 1ll)) {
      for (ll j = 0; j < len; j++) {
        ll u = P[i + j];
        ll v = P[i + len + j];

        P[i + j] = (u + v >= md ? u + v - md : u + v);
        P[i + len + j] = (u - v < 0ll ? u - v + md : u - v);
      }
    }
  }

  if(inverse) {
    ll ninv = minv(P.size(), md);

    for(ll& v : P) v = (v * ninv) % md;
  }
}