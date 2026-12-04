#include "../templates/base_template.hpp"

struct Node { // NOTE: rmb to tweak the aggregates and the lazy tags
  ll val, sum, mn, add = 0;
  bool flip = false;
  ul pri = gen();
  int size = 1;
  Node *l = nullptr, *r = nullptr;
  Node(ll val) : val(val), sum(val), mn(val) {}
};
int size(Node *t) { return t ? t->size : 0; }
ll sum(Node *t) { return t ? t->sum : 0; }
ll mn(Node *t) { return t ? t->mn : OO; }
// NOTE: applies a lazy tag to the whole subtree
void apply(Node *t, ll add, bool flip) {
  if (!t) return;
  t->val += add, t->mn += add, t->add += add;
  t->sum += add * t->size;
  if (flip) swap(t->l, t->r), t->flip ^= 1;
}
void push(Node *t) {
  apply(t->l, t->add, t->flip), apply(t->r, t->add, t->flip);
  t->add = 0, t->flip = false;
}
void pull(Node *t) {
  t->size = 1 + size(t->l) + size(t->r);
  t->sum = t->val + sum(t->l) + sum(t->r);
  t->mn = min({ t->val, mn(t->l), mn(t->r) });
}
// NOTE: the first k elements go to the left part
pair<Node *, Node *> split(Node *t, int k) {
  if (!t) return {};
  push(t);
  if (size(t->l) < k) {
    auto [a, b] = split(t->r, k - size(t->l) - 1);
    t->r = a, pull(t);
    return { t, b };
  }
  auto [a, b] = split(t->l, k);
  t->l = b, pull(t);
  return { a, t };
}
Node *merge(Node *a, Node *b) {
  if (!a || !b) return a ? a : b;
  if (a->pri > b->pri)
    return push(a), a->r = merge(a->r, b), pull(a), a;
  return push(b), b->l = merge(a, b->l), pull(b), b;
}
// NOTE: the new element ends up at index `pos`
Node *insert(Node *t, int pos, ll val) {
  auto [a, b] = split(t, pos);
  return merge(merge(a, new Node(val)), b);
}
Node *erase(Node *t, int pos) {
  auto [a, bc] = split(t, pos);
  return merge(a, split(bc, 1).second);
}
// NOTE: calls f on the treap holding indices [l, r]
Node *on_range(Node *t, int l, int r, auto f) {
  auto [a, bc] = split(t, l);
  auto [b, c] = split(bc, r - l + 1);
  f(b);
  return merge(merge(a, b), c);
}
void inorder(Node *t, auto &out) {
  if (!t) return;
  push(t), inorder(t->l, out), out.P(t->val), inorder(t->r, out);
}
// NOTE: index of the leftmost minimum in t (t must be non-empty)
int first_min(Node *t) {
  push(t); // NOTE: settle pending flips before choosing a side
  if (mn(t->l) == t->mn) return first_min(t->l);
  if (t->val == t->mn) return size(t->l);
  return size(t->l) + 1 + first_min(t->r);
}
