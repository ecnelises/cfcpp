module geometry;

namespace geometry {
int twice_area(Point a, Point b, Point c) {
  Point normal{b.y - a.y, a.x - b.x};
  int signed_area = dot(normal, Point{c.x - a.x, c.y - a.y});
  return signed_area < 0 ? -signed_area : signed_area;
}
} // namespace geometry
