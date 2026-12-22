/* cf-test
purpose = "Deduction of a defaulted spaceship combines integral and floating subobjects into partial_ordering."
clauses = ["class.spaceship","cmp.common"]
mode = "run"
result = 42
*/
#include <compare>
#include <type_traits>
struct Point {
  int a;
  double b;
  auto operator<=>(const Point&) const = default;
};
static_assert(std::is_same_v<decltype(Point{}<=>Point{}), std::partial_ordering>);
int main(){return Point{1,2}<=Point{2,1}?42:1;}
