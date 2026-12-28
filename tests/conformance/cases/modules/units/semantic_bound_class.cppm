export module semantic_bound_class;
export struct Point {
  int x;
  int y;
};
export template<class T, T P> struct Marker {};
export using Answer = Marker<Point, Point{40, 2}>;
