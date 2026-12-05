#include "../templates/base_template.hpp"

// NOTE: start of the smallest rotation, O(n). Two candidates i, j
//       are compared k characters in; the loser jumps past them
int min_rotation(const string &s) {
  int n = S(s), i = 0, j = 1, k = 0;
  while (i < n && j < n && k < n) {
    char a = s[(i + k) % n], b = s[(j + k) % n];
    if (a == b) k++;
    else {
      (a > b ? i : j) += k + 1;
      if (i == j) j++;
      k = 0;
    }
  }
  return min(i, j);
}
