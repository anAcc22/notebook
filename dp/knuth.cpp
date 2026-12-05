#include "../templates/base_template.hpp"

// NOTE: dp[l][r] = min over l <= k < r of dp[l][k] + dp[k + 1][r]
//       + cost(l, r), with dp[i][i] = 0. Returns dp[0][n - 1].
//       O(n^2), needs opt[l][r - 1] <= opt[l][r] <= opt[l + 1][r]
ll knuth(int n, auto cost) {
  V<V<ll>> dp(n, V<ll>(n)), opt(n, V<ll>(n));
  F(i, 0, n) opt[i][i] = i;
  G(len, 2, n) F(l, 0, n - len + 1) {
    ll r = l + len - 1;
    dp[l][r] = OO;
    G(k, opt[l][r - 1], min(opt[l + 1][r], r - 1)) {
      ll val = dp[l][k] + dp[k + 1][r] + cost(l, r);
      if (ckmn(dp[l][r], val)) opt[l][r] = k;
    }
  }
  return dp[0][n - 1];
}
