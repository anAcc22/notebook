#include "../templates/proton_template.hpp"

void lcm_transform(vector<ll>& A, const vector<ll>& primes, ll md) {
  ll N = A.size();
  N--;
  for (int p : primes) {
    for (int i = 1; i * p <= N; i++) {
      A[i * p] = (A[i * p] + A[i]) % md;
    }
  }
}

void lcm_transform_inv(vector<ll>& A, const vector<ll>& primes, ll md) {
  ll N = A.size();
  N--;
  for (int p : primes) {
    for (int i = N / p; i >= 1; i--) {
      A[i * p] = (A[i * p] - A[i] + md) % md;
    }
  }
}