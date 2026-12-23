/* cf-test
purpose = "Argument formation for scalars and pairs is nonthrowing."
clauses = ["allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
int main() {
  A a;
  static_assert(noexcept(std::uses_allocator_construction_args<int>(a, 1)));
  static_assert(
      noexcept(std::uses_allocator_construction_args<std::pair<int, int>>(a)));
  return 42;
}
