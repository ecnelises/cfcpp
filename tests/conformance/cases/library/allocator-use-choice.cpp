/* cf-test
purpose = "Prefer the leading convention when both allocator constructors are viable."
clauses = ["allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
struct Both {
  using allocator_type = A;
  int n;
  Both(int v, const A &) : n(0) {}
  Both(std::allocator_arg_t, const A &, int v) : n(v) {}
};
int main() { return std::make_obj_using_allocator<Both>(A{}, 42).n; }
