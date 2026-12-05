#include "../templates/base_template.hpp"

// NOTE: t = last column of the sorted rotations of s + '#', where
//       '#' is smaller than every letter. Returns s, O(n log n)
string inverse_bwt(const string &t) {
  V<int> idx(S(t)); // NOTE: row k, shifted left once, is row idx[k]
  R::iota(idx, 0);
  R::stable_sort(idx, {}, [&](int i) { return t[i]; });
  string s;
  for (int cur = idx[idx[0]]; S(s) < S(t) - 1; cur = idx[cur]) {
    s += t[cur];
  }
  return s;
}
// NOTE: a string with suffix array sa (0-indexed), using the fewest
//       letters from 'a', or "" if it needs more than 26
string from_suffix_array(const V<int> &sa) {
  int n = S(sa);
  V<int> rank(n + 1, -1); // NOTE: the empty suffix is the smallest
  F(i, 0, n) rank[sa[i]] = i;
  string s(n, 'a');
  char cur = 'a';
  F(i, 1, n) {
    // NOTE: same letter is fine iff the rest is already in order
    if (rank[sa[i - 1] + 1] > rank[sa[i] + 1]) cur++;
    if (cur > 'z') return "";
    s[sa[i]] = cur;
  }
  return s;
}
