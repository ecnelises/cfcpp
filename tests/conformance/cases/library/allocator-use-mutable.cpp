/* cf-test
purpose = "A mutable pair supplies mutable lvalue references to each element argument tuple."
clauses = ["allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
int main() {
  using P = std::pair<int, int>;
  A a;
  P src{0, 0};
  auto w = std::uses_allocator_construction_args<P>(a, src);
  std::get<0>(std::get<1>(w)) = 42;
  return src.first;
}
