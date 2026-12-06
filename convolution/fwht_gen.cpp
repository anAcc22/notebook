#include "../templates/proton_template.hpp"

void fwht_gen(vector<ll>& P, const vector<vector<ll>>& kmat, ll md, bool inverse) {
  ll nloops = 0ll;
  for (ll len = 1; 2 * len <= P.size(); len <<= 1ll) {
    nloops++;
    for (ll i = 0; i < P.size(); i += (len << 1ll)) {
      for (ll j = 0; j < len; j++) {
        ll &u = P[i + j], &v = P[i + len + j];
        tie(u, v) = (!inverse ? 
          pair<ll, ll>((kmat[0ll][0ll] * u + kmat[0ll][1ll] * v) % md, (kmat[1ll][0ll] * u + kmat[1ll][1ll] * v) % md) :
          pair<ll, ll>((kmat[1ll][1ll] * u - kmat[0ll][1ll] * v) % md, (- kmat[1ll][0ll]* u + kmat[0ll][0ll] * v) % md));
      }
    }
  }
  if(inverse) {
    ll multinv = fpw(minv(kmat[0ll][0ll] * kmat[1ll][1ll] - kmat[0ll][1ll] * kmat[1ll][0ll], md), nloops, md);
    for(ll& v : P) v = (v * multinv) % md;
  }
  for(ll& v : P) v = (v + md) % md;
}