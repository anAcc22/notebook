#include "../templates/base_template.hpp"

struct Blocks { // NOTE: 0-indexed point add, range sum in
                // O(sqrt(n))
  int block;
  V<ll> a, sum;
  Blocks(const V<ll> &a, int block = 250)
      : block(block), a(a), sum(S(a) / block + 1) {
    F(i, 0, S(a)) sum[i / block] += a[i];
  }
  void add(int i, ll d) { a[i] += d, sum[i / block] += d; }
  ll query(int l, int r) { // NOTE: inclusive [l, r]
    ll ans = 0;
    while (l <= r && l % block) ans += a[l++];
    while (l + block - 1 <= r) ans += sum[l / block], l += block;
    while (l <= r) ans += a[l++];
    return ans;
  }
};
