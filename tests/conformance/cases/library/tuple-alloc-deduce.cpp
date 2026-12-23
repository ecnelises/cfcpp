/* cf-test
purpose = "Deduction omits the allocator tag and allocator object."
clauses = ["tuple.cnstr","allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
int main() {
  std::tuple t(std::allocator_arg, A{}, 40, 2);
  static_assert(std::is_same_v<decltype(t), std::tuple<int, int>>);
  return std::get<0>(t) + std::get<1>(t);
}
