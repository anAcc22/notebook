#include "../templates/base_template.hpp"

// NOTE: 0-indexed, minimum at the root (ties: leftmost is higher)
//       left/right/parent are -1 if absent, O(n)
struct CartesianTree {
  int root = -1;
  V<int> left, right, parent;
  CartesianTree(const auto &a)
      : left(S(a), -1), right(S(a), -1), parent(S(a), -1) {
    V<int> stk;
    F(i, 0, S(a)) {
      int last = -1;
      while (S(stk) && a[stk.back()] > a[i])
        last = stk.back(), stk.pop_back();
      if (last != -1) left[i] = last, parent[last] = i;
      if (S(stk)) right[stk.back()] = i, parent[i] = stk.back();
      stk.P(i);
    }
    if (S(stk)) root = stk[0];
  }
};
