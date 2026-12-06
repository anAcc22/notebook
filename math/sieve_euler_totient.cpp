#include "../templates/base_template.hpp"

// NOTE: phi[i] for 0 <= i <= n, O(n log log n)
V<int> phi_sieve(int n) {
  V<int> phi(n + 1);
  R::iota(phi, 0);
  F(i, 2, n + 1) if (phi[i] == i) {
    for (ll j = i; j <= n; j += i) phi[j] -= phi[j] / i;
  }
  return phi;
}
