/* cf-test
purpose = "Ignore the allocator when the declared allocator type is incompatible."
clauses = ["allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
struct X {
  using allocator_type = int;
  int n;
  X(int v) : n(v) {}
  X(int, const A &) : n(0) {}
};
int main() { return std::make_obj_using_allocator<X>(A{}, 42).n; }
