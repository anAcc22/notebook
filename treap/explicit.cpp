#include "../templates/base_template.hpp"

// NOTE: ordered by value (a multiset); split(t, x) puts values < x
// on
//       the left. Always reassign the root: root = insert(root, x)
struct Node {
  ll val,
      add = 0; // NOTE: add = lazy tag, still owed by the children
  ul pri = gen();
  int size = 1;
  Node *l = nullptr, *r = nullptr;
  Node(ll val) : val(val) {}
};
int size(Node *t) { return t ? t->size : 0; }
void apply(Node *t, ll add) { // NOTE: adds to the whole subtree
  if (t) t->val += add, t->add += add;
}
void push(Node *t) {
  apply(t->l, t->add), apply(t->r, t->add), t->add = 0;
}
void pull(Node *t) { t->size = 1 + size(t->l) + size(t->r); }
pair<Node *, Node *> split(Node *t, ll x) {
  if (!t) return {};
  push(t);
  if (t->val < x) {
    auto [a, b] = split(t->r, x);
    t->r = a, pull(t);
    return { t, b };
  }
  auto [a, b] = split(t->l, x);
  t->l = b, pull(t);
  return { a, t };
}
Node *merge(Node *a, Node *b) { // NOTE: every value of a <= b's
  if (!a || !b) return a ? a : b;
  if (a->pri > b->pri)
    return push(a), a->r = merge(a->r, b), pull(a), a;
  return push(b), b->l = merge(a, b->l), pull(b), b;
}
Node *insert(Node *t, ll x) {
  auto [a, b] = split(t, x);
  return merge(merge(a, new Node(x)), b);
}
Node *erase(Node *t, ll x) { // NOTE: removes one copy of x, if any
  auto [a, bc] = split(t, x);
  auto [b, c] = split(bc, x + 1);
  if (b) push(b), b = merge(b->l, b->r);
  return merge(merge(a, b), c);
}
// NOTE: calls f on the treap holding the values in [lo, hi]
Node *on_range(Node *t, ll lo, ll hi, auto f) {
  auto [a, bc] = split(t, lo);
  auto [b, c] = split(bc, hi + 1);
  f(b);
  return merge(merge(a, b), c);
}
void inorder(Node *t, auto &out) {
  if (!t) return;
  push(t), inorder(t->l, out), out.P(t->val), inorder(t->r, out);
}
