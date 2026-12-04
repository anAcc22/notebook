#include "../templates/base_template.hpp"

// NOTE: 0-indexed inclusive queries {l, r}; add(i)/del(i) move
// index i
//       in/out of the current window, get() returns its answer
V<ll> mo(const V<ii> &queries, auto add, auto del, auto get,
         int block = 450) {
  V<int> order(S(queries));
  R::iota(order, 0);
  R::sort(order, {}, [&](int i) {
    auto [l, r] = queries[i];
    ll b = l / block;
    return pair{ b, b & 1 ? -r : r };
  });
  V<ll> ans(S(queries));
  int cl = 0, cr = -1;
  for (int i : order) {
    auto [l, r] = queries[i];
    while (cl > l) add(--cl);
    while (cr < r) add(++cr);
    while (cl < l) del(cl++);
    while (cr > r) del(cr--);
    ans[i] = get();
  }
  return ans;
}
