#include "../templates/base_template.hpp"

// NOTE: f goes strictly up, then down. Returns the x in [lo, hi]
//       with the max f(x). For the min, use > instead of <
ll ternary_int(ll lo, ll hi, auto f) {
  while (lo < hi) {
    ll mi = midpoint(lo, hi);
    if (f(mi) < f(mi + 1)) lo = mi + 1; // NOTE: still going up
    else hi = mi;
  }
  return lo;
}
// NOTE: same, on reals. Each step keeps 2/3 of the range
double ternary_real(double lo, double hi, auto f) {
  F(it, 0, 100) {
    double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
    if (f(m1) < f(m2)) lo = m1; // NOTE: the max is not in [lo, m1)
    else hi = m2;
  }
  return lo;
}
