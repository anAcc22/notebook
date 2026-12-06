#include "../templates/base_template.hpp"

// NOTE: len[c] = length of the longest palindrome with center c:
//       even c -> at s[c / 2], odd c -> between s[c / 2] and the
//       next char; s[l..r] is a palindrome iff len[l + r] > r - l
V<int> manacher(const string &s) {
  if (s.empty()) return {};
  string t = "#";
  for (char c : s) t += c, t += '#';
  int m = S(t);
  V<int> rad(m); // NOTE: t[i - rad[i], i + rad[i]] is a palindrome
  for (int i = 0, l = 0, r = 0; i < m; i++) {
    int &k = rad[i];
    if (i < r) k = min(r - i, rad[l + r - i]);
    while (i > k && i + k + 1 < m && t[i - k - 1] == t[i + k + 1])
      k++;
    if (i + k > r) l = i - k, r = i + k;
  }
  return V<int>(B(rad) + 1, E(rad) - 1);
}
