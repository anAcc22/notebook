#include "../templates/base_template.hpp"

// NOTE: #pairs i < j with a[i] > a[j]; sorts `a` as a side effect
ll inversions(auto &a) {
  // NOTE: counts inversions in a[l, r) and sorts it
  auto solve = [&](this auto &&solve, int l, int r) -> ll {
    if (r - l <= 1) return 0;
    int m = midpoint(l, r);
    ll ans = solve(l, m) + solve(m, r);
    for (int i = l, j = m; j < r; j++) {
      while (i < m && a[i] <= a[j]) i++;
      ans += m - i;
    }
    inplace_merge(B(a) + l, B(a) + m, B(a) + r);
    return ans;
  };
  return solve(0, S(a));
}
