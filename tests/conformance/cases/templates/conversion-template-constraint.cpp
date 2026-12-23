/* cf-test
purpose = "Observe constraints when probing conversions in the type system"
clauses = ["temp.deduct.conv","temp.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
struct X {
  template <class T>
    requires std::same_as<T, int>
  operator T() const noexcept {
    return 42;
  }
};
static_assert(std::convertible_to<X, int>);
static_assert(!std::convertible_to<X, double>);
int main() {
  int i = X{};
  return i;
}
