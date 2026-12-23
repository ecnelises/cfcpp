/* cf-test
purpose = "Perform in-place construction and release the allocation during constant evaluation."
clauses = ["allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
constexpr int f() {
  std::allocator<int> a;
  auto p = a.allocate(1);
  int n = *std::uninitialized_construct_using_allocator(p, a, 42);
  std::destroy_at(p);
  a.deallocate(p, 1);
  return n;
}
static_assert(f() == 42);
int main() { return f(); }
