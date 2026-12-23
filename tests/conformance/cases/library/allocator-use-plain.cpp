/* cf-test
purpose = "The arguments for a scalar preserve lvalue identity and omit the allocator."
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
  int n = 42;
  auto b = std::uses_allocator_construction_args<int>(a, n);
  static_assert(std::is_same_v<decltype(b), std::tuple<int &>>);
  return std::get<0>(b);
}
