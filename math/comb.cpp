#include "mint.cpp"

// NOTE: nCk for n up to the given size, O(n) build, O(1) query
struct Comb {
  V<Mint> fact, inv_fact;
  Comb(int n) : fact(n + 1, 1), inv_fact(n + 1) {
    F(i, 1, n + 1) fact[i] = fact[i - 1] * i;
    inv_fact[n] = fact[n].inv();
    H(i, n, 1) inv_fact[i - 1] = inv_fact[i] * i;
  }
  Mint nCk(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * inv_fact[k] * inv_fact[n - k];
  }
};
