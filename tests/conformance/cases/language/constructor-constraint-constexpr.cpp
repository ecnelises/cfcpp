/* cf-test
purpose = "Use a constexpr member in a constructor constraint after class completion."
clauses = ["temp.constr", "class.ctor", "temp.inst"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
template <int N> struct Shape {
  static constexpr int rank() { return N; }
  int value;
  constexpr Shape()
    requires(rank() > 0)
      : value(42) {}
  constexpr Shape(int i)
    requires(rank() < 2)
      : value(i) {}
};
static_assert(std::is_default_constructible_v<Shape<3>>);
static_assert(!std::is_default_constructible_v<Shape<0>>);
static_assert(std::is_constructible_v<Shape<1>, int>);
static_assert(!std::is_constructible_v<Shape<2>, int>);
static_assert(Shape<3>().value == 42);
int main() { return Shape<1>(42).value; }
