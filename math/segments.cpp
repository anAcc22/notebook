#include "../templates/base_template.hpp"

// NOTE: exact while |coordinates| <= 1e9
struct Point {
  ll x, y;
  friend auto operator<=>(Point, Point) = default;
  friend Point operator-(Point a, Point b) {
    return { a.x - b.x, a.y - b.y };
  }
  ll cross(Point p) const { return x * p.y - y * p.x; }
  // NOTE: > 0 iff this -> a -> b turns left (counter-clockwise)
  ll cross(Point a, Point b) const {
    return (a - *this).cross(b - *this);
  }
};
int sgn(ll x) { return (x > 0) - (x < 0); }
// NOTE: do the number ranges [a, b] and [c, d] overlap?
bool inter(ll a, ll b, ll c, ll d) {
  if (a > b) swap(a, b);
  if (c > d) swap(c, d);
  return max(a, c) <= min(b, d);
}
// NOTE: is p on the segment a-b (ends included)?
bool on_segment(Point p, Point a, Point b) {
  return a.cross(b, p) == 0 && inter(p.x, p.x, a.x, b.x)
         && inter(p.y, p.y, a.y, b.y);
}
// NOTE: do segments a-b and c-d meet? (touching counts)
bool check_inter(Point a, Point b, Point c, Point d) {
  if (sgn(a.cross(b, c)) * sgn(a.cross(b, d)) < 0
      && sgn(c.cross(d, a)) * sgn(c.cross(d, b)) < 0)
    return true; // NOTE: a proper X-shaped crossing
  return on_segment(c, a, b) || on_segment(d, a, b)
         || on_segment(a, c, d) || on_segment(b, c, d);
}
