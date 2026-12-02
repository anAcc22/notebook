#include "../templates/proton_template.hpp"

void or_inplace(vector<ll>& P, ll md, bool inverse) {
  for (ll len = 1; 2 * len <= P.size(); len <<= 1ll) {
    for (ll i = 0; i < P.size(); i += (len << 1ll)) {
      for (ll j = 0; j < len; j++) {
        ll u = P[i + j];
        ll v = P[i + len + j];

        if (!inverse) {
          P[i + j] = (u + v >= md ? u + v - md : u + v);
          P[i + len + j] = u;
        } else {
          P[i + j] = v;
          P[i + len + j] = (u - v < 0ll ? u - v + md : u - v);
        }
      }
    }
  }
}