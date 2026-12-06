#include "../templates/base_template.hpp"

// NOTE: p[i] = length of the longest proper prefix of s[0..i] that
//       is also a suffix of s[0..i], O(n)
V<int> prefix_function(const string &s) {
  V<int> p(S(s));
  F(i, 1, S(s)) {
    int j = p[i - 1];
    while (j > 0 && s[i] != s[j]) j = p[j - 1];
    p[i] = j + (s[i] == s[j]);
  }
  return p;
}
