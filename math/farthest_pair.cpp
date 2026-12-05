#include "convex_hull.cpp"

// NOTE: max squared distance between two of the points (n >= 1).
//       Rotating calipers on the hull, O(n log n)
ll farthest_pair(const V<Point> &pts) {
  auto h = convex_hull(pts);
  int n = S(h);
  auto d2 = [](Point a, Point b) {
    Point d = a - b;
    return d.x * d.x + d.y * d.y;
  };
  ll best = d2(h[0], h.back()); // NOTE: enough when n <= 2
  for (int i = 0, j = 1; n > 2 && i < n; i++) {
    Point edge = h[(i + 1) % n] - h[i];
    // NOTE: move j while it gets further from the line of edge i
    while (edge.cross(h[(j + 1) % n] - h[j]) > 0) j = (j + 1) % n;
    best = max({ best, d2(h[i], h[j]), d2(h[(i + 1) % n], h[j]) });
  }
  return best;
}
