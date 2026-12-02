#include "../templates/proton_template.hpp"

void gcd_transform(vector<ll>& A, const vector<ll>& primes, ll md) {
  ll N = A.size();
  N--;
  for (int p : primes) {
    for (int i = N / p; i >= 1; i--) {
      // Suffix accumulation: add larger multiples to smaller coordinates
      A[i] = (A[i] + A[i * p] + md) % md;
    }
  }
}

// Inverse GCD Transform
void gcd_transform_inv(vector<ll>& A, const vector<ll>& primes, ll md) {
  ll N = A.size();
  N--;
  for (int p : primes) {
    for (int i = 1; i * p <= N; i++) {
      A[i] = (A[i] - A[i * p] + md) % md;
    }
  }
}