#include "../templates/base_template.hpp"

// NOTE: splits on any char of `delims`, skipping empty pieces
V<string> split(const string &s, const string &delims = " ") {
  V<string> res;
  string cur;
  for (char c : s) {
    if (!delims.contains(c)) cur += c;
    else if (S(cur)) res.P(cur), cur.clear();
  }
  if (S(cur)) res.P(cur);
  return res;
}
