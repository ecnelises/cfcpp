/* cf-test
purpose = "Check the edition-specific requirement for a nondefault element"
clauses = ["range.single.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct A {
  int n;
  A() = delete;
  A(int x) : n(x) {}
};
using V = r::single_view<A>;
static_assert(std::default_initializable<V> == (__cplusplus == 202002L));
int main() {
  V v(std::in_place, 42);
  return v.front().n;
}
