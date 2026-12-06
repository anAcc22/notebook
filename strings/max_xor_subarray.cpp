#include "../templates/base_template.hpp"

struct XorTrie {
  static constexpr int BITS = 30; // WARN: values must be < 2^BITS
  V<array<int, 2>> nxt = V<array<int, 2>>(1); // NOTE: 0 = no child
  void insert(ll x) {
    int u = 0;
    H(b, BITS - 1, 0) {
      int c = Z(x, b);
      if (!nxt[u][c]) nxt[u][c] = S(nxt), nxt.P({});
      u = nxt[u][c];
    }
  }
  ll max_xor(ll x) { // NOTE: max of x ^ y over inserted y
    ll res = 0;
    int u = 0;
    H(b, BITS - 1, 0) {
      int c = Z(x, b);
      if (nxt[u][!c]) res |= 1LL << b, u = nxt[u][!c];
      else u = nxt[u][c];
    }
    return res;
  }
};
// NOTE: over non-empty subarrays, via prefix XORs
ll max_xor_subarray(const V<ll> &a) {
  XorTrie trie;
  trie.insert(0);
  ll prefix = 0, best = 0;
  for (ll x : a) {
    prefix ^= x, ckmx(best, trie.max_xor(prefix));
    trie.insert(prefix);
  }
  return best;
}
