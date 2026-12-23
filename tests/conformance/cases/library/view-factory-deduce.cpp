/* cf-test
purpose = "Deduce single_view and index the element"
clauses = ["range.single.view","range.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  r::single_view v(42);
  static_assert(r::view<decltype(v)>);
  return v[0];
}
