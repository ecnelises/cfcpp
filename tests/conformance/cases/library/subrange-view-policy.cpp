/* cf-test
purpose = "Follow the draft-specific default initialization requirement for a view"
clauses = ["range.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct V : r::view_interface<V> {
  int *p;
  V() = delete;
  V(int *x) : p(x) {}
  int *begin();
  int *end();
};
static_assert(r::view<V> == (__cplusplus > 202002L));
int main() { return 42; }
