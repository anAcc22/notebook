#include "segments.cpp"

// NOTE: 1 inside, 0 on the boundary, -1 outside. Any simple polygon
//       (convex or not), vertices in order (either direction), O(n)
int in_polygon(Point p, const V<Point> &poly) {
  bool inside = false;
  F(i, 0, S(poly)) {
    Point a = poly[i], b = poly[(i + 1) % S(poly)];
    if (on_segment(p, a, b)) return 0;
    if (a.y > b.y) swap(a, b);
    // NOTE: does the ray from p to the right cross a-b? The y range
    //       is half-open so a shared vertex is counted once
    if (a.y <= p.y && p.y < b.y && a.cross(b, p) > 0) inside ^= 1;
  }
  return inside ? 1 : -1;
}
