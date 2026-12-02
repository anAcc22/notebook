#include "../templates/proton_template.hpp"

void lcm_transform(vector<ll>& A, const vector<ll>& primes, ll md) {
  ll N = A.size();
  N--;
  for (int p : primes) {
    for (int i = 1; i * p <= N; i++) {
      // Since we are moving forward, we add the value of a smaller coordinate
      // to its higher multiple (exponent of p increases by 1)
      A[i * p] = (A[i * p] + A[i]) % MOD;
    }
  }
}

// Inverse LCM Transform
void lcm_transform_inv(vector<ll>& A, const vector<ll>& primes, ll md) {
  ll N = A.size();
  N--;
  for (int p : primes) {
    for (int i = N / p; i >= 1; i--) {
      A[i * p] = (A[i * p] - A[i] + MOD) % MOD;
    }
  }
}