/* cf-test
purpose = "An empty tuple retains its trivial default constructor after allocator construction."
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
  std::tuple<> t(std::allocator_arg, A{});
  static_assert(std::is_trivially_default_constructible_v<decltype(t)>);
  return t == std::tuple<>{} ? 42 : 0;
}
