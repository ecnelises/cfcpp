/* cf-test
purpose = "Support template-template parameters in semantic modules"
clauses = ["module.interface", "temp.param", "temp.arg.template"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_ttp.cppm"]
*/
#include <type_traits>
import semantic_ttp;

static_assert(std::is_same_v<Wrap<Box, int>, Box<int>>);
static_assert(Rebind<Box, int>{{42}}.get() == 42);
static_assert(unwrap(Box<int>{42}) == 42);

int main() {
  Rebind<Box, int> r{{42}};
  return (r.get() == 42 && unwrap(r.inner) == 42) ? 0 : 1;
}
