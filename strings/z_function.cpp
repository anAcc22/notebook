#include "../templates/base_template.hpp"

V<int> z_function(const string &s) { // NOTE: z[0] = 0 by convention
  int n = S(s);
  V<int> z(n);
  for (int i = 1, l = 0, r = 0; i < n; i++) { // NOTE: [l, r) = box
    if (i < r) z[i] = min(r - i, z[i - l]);
    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
    if (i + z[i] > r) l = i, r = i + z[i];
  }
  return z;
}
