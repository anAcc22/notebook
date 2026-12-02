#include "../templates/proton_template.hpp"

void fwht_gen(vector<ll>& P, const vector<vector<ll>>& kmat, ll md, bool inverse) {
  ll nloops = 0ll;
  for (ll len = 1; 2 * len <= P.size(); len <<= 1ll) {
    nloops++;
    for (ll i = 0; i < P.size(); i += (len << 1ll)) {
      for (ll j = 0; j < len; j++) {
        ll u = P[i + j];
        ll v = P[i + len + j];

        if (!inverse) {
          P[i + j] = (kmat[0ll][0ll] * u + kmat[0ll][1ll] * v) % md;
          P[i + len + j] = (kmat[1ll][0ll] * u + kmat[1ll][1ll] * v) % md;
        } else {
          P[i + j] = (kmat[1ll][1ll] * u - kmat[0ll][1ll] * v) % md;
          P[i + len + j] = (- kmat[1ll][0ll]* u + kmat[0ll][0ll] * v) % md;
        }
      }
    }
  }

  if(inverse) {
    ll detinv = minv((((kmat[0ll][0ll] * kmat[1ll][1ll] - kmat[0ll][1ll] * kmat[1ll][0ll]) % md) + md) % md, md);
    ll multinv = fpw(detinv, nloops, md);

    for(ll& v : P) {
      v *= multinv;
      v %= md;
    }
  }
  for(ll& v : P) {
    v += md;
    v %= md;
  }
}