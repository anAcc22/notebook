#include "../templates/proton_template.hpp"

void and_inplace(vector<ll>& P, ll md, bool inverse) {
  for (ll len = 1; 2 * len <= P.size(); len <<= 1ll) {
    for (ll i = 0; i < P.size(); i += (len << 1ll)) {
      for (ll j = 0; j < len; j++) {
        ll u = P[i + j];
        ll v = P[i + len + j];

        if (!inverse) {
          P[i + j] = v;
          P[i + len + j] = (u + v >= md ? u + v - md : u + v);
        } else {
          P[i + j] = (v - u < 0ll ? v - u + md : v - u);
          P[i + len + j] = u;
        }
      }
    }
  }
}