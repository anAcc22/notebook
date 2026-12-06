#include "../templates/base_template.hpp"

constexpr ll MOD = 1'000'000'007; // WARN: rmb to tweak
void madd(ll &x, ll y) { x = ((x + y) % MOD + MOD) % MOD; }
ll mpow(ll b, ll p) { // NOTE: b^p mod MOD, O(log p)
  ll res = 1;
  for (b = (b % MOD + MOD) % MOD; p; p /= 2, b = b * b % MOD)
    if (p & 1) res = res * b % MOD;
  return res;
}
