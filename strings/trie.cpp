#include "../templates/base_template.hpp"

struct Trie { // NOTE: lowercase letters, node 0 is the root
  struct Node {
    array<int, 26> nxt{}; // NOTE: 0 = no child
    int prefix_cnt = 0, end_cnt = 0;
  };
  V<Node> nodes = V<Node>(1);
  void insert(const string &s) {
    int u = 0;
    for (char ch : s) {
      nodes[u].prefix_cnt++;
      int c = ch - 'a';
      if (!nodes[u].nxt[c]) nodes[u].nxt[c] = S(nodes), nodes.P({});
      u = nodes[u].nxt[c];
    }
    nodes[u].prefix_cnt++, nodes[u].end_cnt++;
  }
  int count_prefix(
      const string &s) { // NOTE: #words starting with s
    int u = 0;
    for (char ch : s) {
      u = nodes[u].nxt[ch - 'a'];
      if (!u) return 0;
    }
    return nodes[u].prefix_cnt;
  }
};
