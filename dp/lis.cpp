#include "../templates/base_template.hpp"

// NOTE: length of the longest strictly increasing subsequence,
//       O(n log n). For non-decreasing, use upper_bound instead
int lis(const V<ll> &a) {
  V<ll> tail; // NOTE: tail[k] = smallest end of one of length k + 1
  for (ll x : a) {
    auto it = R::lower_bound(tail, x);
    if (it == E(tail)) tail.P(x);
    else *it = x;
  }
  return S(tail);
}
