#include "../templates/base_template.hpp"

// NOTE: std::bitset, but n is picked at runtime. Both sides of a
//       binary op must have the same n. Bits >= n are kept at 0
struct Bitset {
  int n;
  V<ul> w; // NOTE: bit i is bit i % 64 of w[i / 64]
  explicit Bitset(int n) : n(n), w((n + 63) / 64) {}
  bool operator[](int i) const { return w[i / 64] >> i % 64 & 1; }
  void flip(int i) { w[i / 64] ^= 1ULL << i % 64; }
  void set(int i, bool v = 1) {
    if ((*this)[i] != v) flip(i);
  }
  int count() const {
    int c = 0;
    for (ul x : w) c += popcount(x);
    return c;
  }
  int next(int i) const { // NOTE: first set bit >= i, or n if none
    for (int j = i / 64; j < S(w); j++) {
      ul x = j == i / 64 ? w[j] >> i % 64 << i % 64 : w[j];
      if (x) return j * 64 + countr_zero(x);
    }
    return n;
  }
  Bitset &trim() {
    if (n % 64) w.back() &= (1ULL << n % 64) - 1;
    return *this;
  }
  ul at(ll j) const { return 0 <= j && j < S(w) ? w[j] : 0; }
  // NOTE: to add an op, write its op= with zip
  Bitset &zip(const Bitset &o, auto f) {
    F(j, 0, S(w)) w[j] = f(w[j], o.w[j]);
    return *this;
  }
  Bitset &operator&=(const Bitset &o) { return zip(o, bit_and()); }
  Bitset &operator|=(const Bitset &o) { return zip(o, bit_or()); }
  Bitset &operator^=(const Bitset &o) { return zip(o, bit_xor()); }
  Bitset &operator-=(const Bitset &o) { // NOTE: set difference
    return zip(o, [](ul a, ul b) { return a & ~b; });
  }
  Bitset &operator<<=(int k) { // NOTE: bit i moves to i + k
    int q = k / 64, r = k % 64;
    H(j, S(w) - 1, 0) {
      w[j] = at(j - q) << r | (r ? at(j - q - 1) >> (64 - r) : 0);
    }
    return trim();
  }
  Bitset &operator>>=(int k) { // NOTE: bit i moves to i - k
    int q = k / 64, r = k % 64;
    F(j, 0, S(w)) {
      w[j] = at(j + q) >> r | (r ? at(j + q + 1) << (64 - r) : 0);
    }
    return *this;
  }
  Bitset operator~() const {
    Bitset b = *this;
    for (ul &x : b.w) x = ~x;
    return b.trim();
  }
  bool operator==(const Bitset &) const = default;
// NOTE: makes a & b, a << k, ... from &=, <<=, ...
#define BIN(op)                                                    \
  friend Bitset operator op(Bitset a, const auto &b) {             \
    return a op##= b;                                              \
  }
  BIN(&) BIN(|) BIN(^) BIN(-) BIN(<<) BIN(>>)
};
