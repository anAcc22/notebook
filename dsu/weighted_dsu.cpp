#include "../templates/base_template.hpp"

// NOTE: facts h[x] - h[y] = d; for parity (same/different), use ^
//       instead of + and -, and remove `d = -d`
struct WeightedDSU {
  V<int> parent, size;
  V<ll> pot; // NOTE: h[x] - h[parent[x]], h[x] - h[root] after find
  WeightedDSU(int n) : parent(n), size(n, 1), pot(n) {
    R::iota(parent, 0);
  }
  int find(int x) {
    if (parent[x] == x) return x;
    int root = find(parent[x]);
    pot[x] += pot[parent[x]]; // NOTE: before parent[x] changes
    return parent[x] = root;
  }
  bool add_fact(int x, int y,
                ll d) { // NOTE: false if contradiction
    int rx = find(x), ry = find(y);
    if (rx == ry) return pot[x] - pot[y] == d;
    if (size[rx] < size[ry]) swap(x, y), swap(rx, ry), d = -d;
    parent[ry] = rx, size[rx] += size[ry];
    pot[ry] = pot[x] - pot[y] - d;
    return true;
  }
  optional<ll> diff(int x, int y) { // NOTE: h[x] - h[y] if known
    if (find(x) != find(y)) return nullopt;
    return pot[x] - pot[y];
  }
};
