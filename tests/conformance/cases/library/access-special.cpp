/* cf-test
purpose = "Unrelated-context checks exclude private constructors, assignments and conversion functions."
clauses = ["class.access","meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
class X {
  X() = default;
  X(int);
  X(const X &) = default;
  X &operator=(const X &) = default;
  operator int() const;
};
static_assert(!std::is_default_constructible_v<X>);
static_assert(!std::is_convertible_v<int, X>);
static_assert(!std::is_convertible_v<X, int>);
static_assert(!std::is_copy_constructible_v<X>);
static_assert(!std::is_copy_assignable_v<X>);
int main() { return 42; }
