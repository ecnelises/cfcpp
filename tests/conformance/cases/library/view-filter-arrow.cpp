/* cf-test
purpose = "Forward arrow access while testing a data member pointer."
clauses = ["range.filter.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
struct Point {
  bool keep;
  int x;
};
int main() {
  Point a[] = {{false, 11}, {true, 20}};
  auto v = a | std::views::filter(&Point::keep);
  auto i = v.begin();
  i->x += 22;
  return a[1].x;
}
