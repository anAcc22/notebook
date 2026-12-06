#include "../templates/base_template.hpp"

// NOTE: linear sieve, O(n); spf[i] = smallest prime factor of i
struct Sieve {
  V<int> spf, primes;
  Sieve(int n) : spf(n + 1) {
    F(i, 2, n + 1) {
      if (!spf[i]) spf[i] = i, primes.P(i);
      for (int p : primes) {
        if (p > spf[i] || i * p > n) break;
        spf[i * p] = p;
      }
    }
  }
  bool is_prime(int x) { return x >= 2 && spf[x] == x; }
  V<int> factor(int x) { // NOTE: ascending, O(log x)
    V<int> res;
    for (; x > 1; x /= spf[x]) res.P(spf[x]);
    return res;
  }
};
