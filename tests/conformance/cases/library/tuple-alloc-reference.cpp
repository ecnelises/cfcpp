/* cf-test
purpose = "A scalar reference remains bound to the original variable."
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
  int a = 40;
  std::tuple<int &, int> t(std::allocator_arg, A{}, a, 2);
  std::get<0>(t) += std::get<1>(t);
  return a;
}
