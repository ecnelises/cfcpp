/* cf-test
purpose = "Support C++26 delete reasons and C++23 auto(x) decay-copy in semantic modules"
clauses = ["module.interface", "dcl.fct.def.delete", "expr.type.conv"]
mode = "run"
result = 0
years = [26]
units = ["units/semantic_delete_decay.cppm"]
*/
#include <type_traits>
import semantic_delete_decay;

static_assert(Guarded<int>{42}.get() == 42);
static_assert(std::is_same_v<decltype(clone_val(42)), int>);
static_assert(clone_val(42) == 42);
static_assert(clone_brace(42) == 42);

int main() {
  int a = 42;
  Guarded<int> g{clone_val(a)};
  return (g.get() == 42 && clone_brace(a) == 42) ? 0 : 1;
}
