#include "../templates/base_template.hpp"

struct Frac { // NOTE: kept normalized: q > 0 and gcd(p, q) == 1
  ll p, q;
  Frac(ll p_, ll q_ = 1) {
    if (q_ < 0) p_ = -p_, q_ = -q_;
    ll g = gcd(p_, q_);
    p = p_ / g, q = q_ / g;
  }
  bool operator==(const Frac &) const = default;
  auto operator<=>(const Frac &o) const {
    return (__int128)p * o.q <=> (__int128)o.p * q;
  }
};
