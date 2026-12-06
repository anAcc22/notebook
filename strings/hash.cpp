#include "../templates/base_template.hpp"

// NOTE: mod 2^61 - 1, random base, P(collision) ~ 2^-61 per check;
//       hashes of different strings are comparable
struct Hash {
  static constexpr ul MOD = (1ULL << 61) - 1;
  static inline const ul base = gen() % (MOD - 256) + 256;
  static ul mul(ul a, ul b) {
    auto c = (unsigned __int128)a * b;
    ul r = ul(c & MOD) + ul(c >> 61);
    return r >= MOD ? r - MOD : r;
  }
  V<ul> pre, pw; // NOTE: pre[i] = hash of s[0, i)
  Hash(const string &s) : pre(S(s) + 1), pw(S(s) + 1, 1) {
    F(i, 0, S(s)) {
      pre[i + 1] = (mul(pre[i], base) + (unsigned char)s[i]) % MOD;
      pw[i + 1] = mul(pw[i], base);
    }
  }
  ul get(int l, int r) { // NOTE: hash of s[l..r], inclusive
    return (pre[r + 1] + MOD - mul(pre[l], pw[r - l + 1])) % MOD;
  }
};
