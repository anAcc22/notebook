#include "extended_euclid.cpp"

// NOTE: x = a1 (mod m1) and x = a2 (mod m2), the moduli may share
//       factors. Returns {x, lcm(m1, m2)} with 0 <= x < lcm, or
//       nullopt if no x works. The lcm must fit in ll
optional<ii> crt(ll a1, ll m1, ll a2, ll m2) {
  auto [g, p, q] = ext_gcd(m1, m2);
  if ((a2 - a1) % g) return nullopt;
  ll l = m1 / g * m2;
  // NOTE: x = a1 + m1 t, where m1 t = a2 - a1 (mod m2)
  __int128 t = (__int128)((a2 - a1) / g) * p % (m2 / g);
  return ii{ ll(((a1 + m1 * t) % l + l) % l), l };
}
