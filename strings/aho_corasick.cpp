#include "../templates/base_template.hpp"

struct AhoCorasick { // NOTE: lowercase letters, node 0 is the root
  V<array<int, 26>> nxt = V<array<int, 26>>(1); // NOTE: 0 = none
  V<int> link = V<int>(1); // NOTE: longest proper suffix in trie
  V<int> out = V<int>(1);  // NOTE: #patterns that are suffixes
  V<int> order;            // NOTE: BFS order, filled by build
  int insert(const string &s) { // NOTE: returns the end node
    int u = 0;
    for (char ch : s) {
      int c = ch - 'a';
      if (!nxt[u][c]) {
        nxt[u][c] = S(nxt), nxt.P({}), link.P(0), out.P(0);
      }
      u = nxt[u][c];
    }
    out[u]++;
    return u;
  }
  void build() { // NOTE: call once, after all insertions
    order = { 0 };
    F(i, 0, S(order)) {
      int u = order[i];
      F(c, 0, 26) {
        int v = nxt[u][c];
        if (!v) nxt[u][c] = nxt[link[u]][c];
        else {
          link[v] = u ? nxt[link[u]][c] : 0;
          out[v] += out[link[v]], order.P(v);
        }
      }
    }
  }
  ll count(const string &s) { // NOTE: total #matches of patterns
    ll res = 0;
    int u = 0;
    for (char ch : s) u = nxt[u][ch - 'a'], res += out[u];
    return res;
  }
};
