#include "../templates/base_template.hpp"

// NOTE: a, b >= 0; returns {g, x, y} with a x + b y = g,
//       g = gcd(a, b), |x| <= b and |y| <= a
array<ll, 3> ext_gcd(ll a, ll b) {
  if (!b) return { a, 1, 0 };
  auto [g, x, y] = ext_gcd(b, a % b);
  return { g, y, x - a / b * y };
}
