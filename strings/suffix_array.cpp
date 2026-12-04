#include "../templates/base_template.hpp"

// NOTE: sa = start indices of the sorted suffixes, rank[sa[i]] = i,
//       lcp[i] = LCP of the suffixes at sa[i] and sa[i + 1]
struct SuffixArray {
  string s;
  V<int> sa, rank, lcp;
  SuffixArray(const string &str) : s(str) {
    string t = s + '\0'; // NOTE: sentinel, s must not contain '\0'
    int n = S(t);
    V<int> c(n), tmp(n), cnt(n);
    sa.resize(n), R::iota(sa, 0);
    R::sort(sa, {}, [&](int i) { return (unsigned char)t[i]; });
    F(i, 1, n) c[sa[i]] = c[sa[i - 1]] + (t[sa[i]] != t[sa[i - 1]]);
    for (int k = 1; k < n && c[sa[n - 1]] < n - 1; k *= 2) {
      auto key = [&](int i) { return ii{ c[i], c[(i + k) % n] }; };
      F(i, 0, n) tmp[i] = (sa[i] - k + n) % n; // NOTE: by 2nd half
      R::fill(cnt, 0);
      F(i, 0, n) cnt[c[i]]++;
      F(i, 1, n) cnt[i] += cnt[i - 1];
      H(i, n - 1, 0) sa[--cnt[c[tmp[i]]]] = tmp[i]; // NOTE: stable
      tmp[sa[0]] = 0;
      F(i, 1, n) {
        int a = sa[i - 1], b = sa[i];
        tmp[b] = tmp[a] + (key(a) != key(b));
      }
      swap(c, tmp);
    }
    sa.erase(B(sa)), n--; // NOTE: drop the sentinel suffix
    rank.resize(n), lcp.resize(max(n - 1, 0));
    F(i, 0, n) rank[sa[i]] = i;
    for (int i = 0, h = 0; i < n; i++) { // NOTE: Kasai, O(n)
      if (rank[i] == n - 1) h = 0;
      else {
        int j = sa[rank[i] + 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[rank[i]] = h, h -= h > 0;
      }
    }
  }
  int count(const string &t) { // NOTE: #occurrences of t in s
    auto lo = R::partition_point(
        sa, [&](int i) { return s.compare(i, S(t), t) < 0; });
    auto hi = R::partition_point(
        sa, [&](int i) { return s.compare(i, S(t), t) <= 0; });
    return hi - lo;
  }
};
