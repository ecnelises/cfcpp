/* cf-test
purpose = "Build a scalar pair through two independent argument lists."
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
  using P = std::pair<int, int>;
  auto p = std::make_obj_using_allocator<P>(A{}, 12, 30);
  return p.first + p.second;
}
