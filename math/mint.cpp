#include "../templates/base_template.hpp"

struct Mint {
  static constexpr ll MOD = 1'000'000'007; // WARN: rmb to tweak
  ll v; // NOTE: always in [0, MOD)
  constexpr Mint(ll x = 0) : v(x % MOD) { v += v < 0 ? MOD : 0; }
  constexpr Mint pow(ll p) const {
    Mint ans = 1, b = *this;
    for (; p; p /= 2, b *= b)
      if (p & 1) ans *= b;
    return ans;
  }
  constexpr Mint inv() const { return pow(MOD - 2); } // MOD prime
  constexpr Mint &operator+=(Mint o) {
    v += o.v - MOD, v += v < 0 ? MOD : 0;
    return *this;
  }
  constexpr Mint &operator-=(Mint o) {
    v -= o.v, v += v < 0 ? MOD : 0;
    return *this;
  }
  constexpr Mint &operator*=(Mint o) {
    return v = v * o.v % MOD, *this;
  }
  constexpr Mint &operator/=(Mint o) { return *this *= o.inv(); }
  constexpr Mint operator-() const { return Mint() - *this; }
  friend constexpr Mint operator+(Mint a, Mint b) { return a += b; }
  friend constexpr Mint operator-(Mint a, Mint b) { return a -= b; }
  friend constexpr Mint operator*(Mint a, Mint b) { return a *= b; }
  friend constexpr Mint operator/(Mint a, Mint b) { return a /= b; }
  friend constexpr bool operator==(Mint a, Mint b) = default;
  friend ostream &operator<<(ostream &os, Mint x) {
    return os << x.v;
  }
};
