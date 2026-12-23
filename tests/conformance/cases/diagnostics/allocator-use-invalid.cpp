/* cf-test
purpose = "An allocator-aware type needs a constructor taking the supplied allocator."
clauses = ["allocator.uses.construction"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
struct X {
  using allocator_type = A;
  X(int) {}
};
int main() {
  A a;
  auto x = std::make_obj_using_allocator<X>(a, 42); // cf-fail
  return 0;
}
