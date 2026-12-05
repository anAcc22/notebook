#include "../templates/base_template.hpp"

// NOTE: the xors of all subsets of the inserted numbers (>= 0),
//       O(63) per call. There are 2^rank different subset xors
struct XorBasis {
  array<ll, 63> b{}; // NOTE: b[i] is 0 or has highest bit i
  int rank = 0;
  bool insert(ll x) { // NOTE: false if x could already be made
    H(i, 62, 0) if (Z(x, i)) {
      if (!b[i]) return b[i] = x, rank++, true;
      x ^= b[i];
    }
    return false;
  }
  bool can_make(ll x) { // NOTE: does some subset xor to x?
    H(i, 62, 0) if (Z(x, i)) {
      if (!b[i]) return false;
      x ^= b[i];
    }
    return true;
  }
  ll max_xor(ll x = 0) { // NOTE: max of x ^ (some subset xor)
    H(i, 62, 0) ckmx(x, x ^ b[i]);
    return x;
  }
};
