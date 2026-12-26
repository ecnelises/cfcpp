/* cf-test
purpose = "Support decltype(expr) in semantic template type patterns"
clauses = ["module.interface", "dcl.type.simple", "temp.dep.type"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_decltype.cppm"]
*/
#include <type_traits>
import semantic_decltype;

static_assert(std::is_same_v<ValType<42>, int>);
static_assert(std::is_same_v<ValType<42L>, long>);
static_assert(std::is_same_v<ValType<true>, bool>);
static_assert(std::is_same_v<SumType<1, 2.5>, double>);
static_assert(std::is_same_v<SumType<short(1), short(2)>, int>);

static_assert(std::is_same_v<AutoWrap<42L>::type, long>);
static_assert(AutoWrap<42L>::k == 42L);
static_assert(AutoWrap<42L>{42L}.get() == 42L);
static_assert(std::is_same_v<decltype(sum_auto<1, 2.5>()), double>);
static_assert(sum_auto<1, 2.5>() == 3.5);
static_assert(std::is_same_v<decltype(sum_var<1, 2L>), const long>);
static_assert(sum_var<1, 2L> == 3L);

int main() {
  AutoWrap<42L> w{42L};
  return (w.get() == 42L && sum_auto<40, 2L>() == 42L && sum_var<20, 22> == 42)
             ? 0
             : 1;
}
