#include "../templates/base_template.hpp"

ll phi(ll n) { // NOTE: O(sqrt(n))
  ll ans = n;
  for (ll p = 2; p * p <= n; p++) {
    if (n % p) continue;
    while (n % p == 0) n /= p;
    ans -= ans / p;
  }
  return n > 1 ? ans - ans / n : ans;
}
