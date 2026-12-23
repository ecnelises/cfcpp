/* cf-test
purpose = "Propagate a templated conversion exception specification to a trait query"
clauses = ["temp.deduct.conv","except.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
struct A {
  int value;
  template <class T> constexpr operator T() const noexcept { return T(value); }
};
static_assert(std::is_nothrow_convertible_v<A, int>);
int main() { return A{42}; }
