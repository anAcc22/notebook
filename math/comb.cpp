#include "mod.cpp"

// NOTE: nCk for n up to the given size, O(n) build, O(1) query
struct Comb {
  V<ll> fact, inv_fact;
  Comb(int n) : fact(n + 1, 1), inv_fact(n + 1) {
    F(i, 1, n + 1) fact[i] = fact[i - 1] * i % MOD;
    inv_fact[n] = mpow(fact[n], MOD - 2);
    H(i, n, 1) inv_fact[i - 1] = inv_fact[i] * i % MOD;
  }
  ll nCk(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * inv_fact[k] % MOD * inv_fact[n - k] % MOD;
  }
};
