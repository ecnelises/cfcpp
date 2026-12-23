/* cf-test
purpose = "A scalar construction argument list must satisfy the constructibility mandate."
clauses = ["allocator.uses.construction"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
struct X {
  X(int) = delete;
};
int main() {
  A a;
  auto t = std::uses_allocator_construction_args<X>(a, 42); // cf-fail
  return 0;
}
