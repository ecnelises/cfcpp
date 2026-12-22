import geometry;
import std;

int main() {
  using geometry::Point;
  constexpr Point a{2, 1}, b{8, 1}, c{2, 8};
  static_assert(geometry::dot(a, c) == 12);
  std::println("Twice the area is {}", geometry::twice_area(a, b, c));
}
