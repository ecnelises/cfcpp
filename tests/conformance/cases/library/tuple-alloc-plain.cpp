/* cf-test
purpose = "Construct two scalar elements while ignoring the allocator."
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
  std::tuple<int, int> t(std::allocator_arg, A{}, 40, 2);
  return std::get<0>(t) + std::get<1>(t);
}
