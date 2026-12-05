#include "../templates/base_template.hpp"

// NOTE: min squared distance between two of the points (n >= 2).
//       Sweep by x, keep the points within the best distance in a
//       set sorted by y, O(n log n)
ll closest_pair(V<ii> pts) {
  R::sort(pts);
  auto by_y = [](ii a, ii b) {
    return pair{ a[1], a[0] } < pair{ b[1], b[0] };
  };
  set<ii, decltype(by_y)> near;
  ll best = OO;
  for (int i = 0, j = 0; j < S(pts); j++) {
    auto [x, y] = pts[j];
    while (i < j && (x - pts[i][0]) * (x - pts[i][0]) >= best) {
      near.erase(pts[i++]);
    }
    ll d = sqrtl(best) + 1; // NOTE: only check |dy| <= d
    for (auto it = near.lower_bound({ LLONG_MIN, y - d });
         it != E(near) && (*it)[1] <= y + d; it++) {
      ll dx = (*it)[0] - x, dy = (*it)[1] - y;
      ckmn(best, dx * dx + dy * dy);
    }
    near.insert(pts[j]);
  }
  return best;
}
