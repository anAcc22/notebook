#include "../templates/base_template.hpp"

struct Point {
  ll x, y;
  auto operator<=>(const Point &) const = default;
};
// NOTE: > 0 iff o -> a -> b turns left (counter-clockwise)
ll cross(Point o, Point a, Point b) {
  return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}
// NOTE: counter-clockwise from the lowest leftmost point,
//       duplicate points are fine
V<Point> convex_hull(V<Point> pts, bool keep_collinear = false) {
  O(pts);
  if (S(pts) <= 2) return pts;
  auto bad = [&](Point a, Point b, Point c) { // NOTE: pop b?
    return keep_collinear ? cross(a, b, c) < 0
                          : cross(a, b, c) <= 0;
  };
  V<Point> hull;
  F(pass, 0, 2) { // NOTE: lower hull, then upper hull
    int start = S(hull);
    for (Point p : pts) {
      while (S(hull) >= start + 2
             && bad(hull.end()[-2], hull.back(), p))
        hull.pop_back();
      hull.P(p);
    }
    hull.pop_back(), R::reverse(pts);
  }
  if (S(hull) == 2 * S(pts) - 2) return pts; // NOTE: all collinear
  return hull;
}
