#include "../templates/base_template.hpp"

// NOTE: 0-indexed, point assign, inclusive range query, O(log n);
//       roots[k] is version k, old versions are never modified
template <typename T>
struct PersistentSegTree {
  static constexpr T ID = 0;              // WARN: identity
  static T op(T x, T y) { return x + y; } //       of `op`
  struct Node {
    T val;
    Node *l = nullptr, *r = nullptr;
  };
  int n;
  V<Node *> roots;
  PersistentSegTree(const V<T> &a)
      : n(S(a)), roots{ build(a, 0, n - 1) } {}
  Node *pull(Node *l, Node *r) {
    return new Node{ op(l->val, r->val), l, r };
  }
  Node *build(const V<T> &a, int tl, int tr) {
    if (tl == tr) return new Node{ a[tl] };
    int tm = midpoint(tl, tr);
    return pull(build(a, tl, tm), build(a, tm + 1, tr));
  }
  Node *update(Node *u, int tl, int tr, int pos, T val) {
    if (tl == tr) return new Node{ val };
    int tm = midpoint(tl, tr);
    if (pos <= tm)
      return pull(update(u->l, tl, tm, pos, val), u->r);
    return pull(u->l, update(u->r, tm + 1, tr, pos, val));
  }
  T query(Node *u, int tl, int tr, int l, int r) {
    if (r < tl || tr < l) return ID;
    if (l <= tl && tr <= r) return u->val;
    int tm = midpoint(tl, tr);
    return op(query(u->l, tl, tm, l, r),
              query(u->r, tm + 1, tr, l, r));
  }
  Node *update(Node *root, int pos,
               T val) { // NOTE: returns new root
    return update(root, 0, n - 1, pos, val);
  }
  T query(Node *root, int l, int r) {
    return query(root, 0, n - 1, l, r);
  }
};
