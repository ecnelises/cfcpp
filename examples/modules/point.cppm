export module geometry:point;

export namespace geometry {
struct Point {
  int x;
  int y;
};
constexpr int dot(Point a, Point b) { return a.x * b.x + a.y * b.y; }
} // namespace geometry
