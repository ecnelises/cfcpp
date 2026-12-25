/* cf-test
purpose = "Round-trip function-pointer non-type template parameters, overloads, and null defaults through semantic module interfaces."
clauses = ["module.interface", "temp.arg.nontype"]
mode = "run"
result = 42
units = ["units/semantic_fn_ptr_templates.cppm"]
*/
#include <type_traits>
import semantic_fn_ptr_templates;

static_assert(std::is_same_v<TwiceCaller, Caller<&twice>>);
static_assert(std::is_same_v<Alias<&twice>, TwiceCaller>);
static_assert(std::is_same_v<NullCaller, Caller<>>);
static_assert(!std::is_same_v<TwiceCaller, PickCaller>);

int main() {
  auto a = make_twice(10);
  auto b = make_pick(12);
  auto c = make_null(20);
  return a.x + b.x + c.x;
}
