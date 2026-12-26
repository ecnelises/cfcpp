/* cf-test
purpose = "Support custom-body destructors in semantic class templates"
clauses = ["module.interface", "class.dtor", "temp.constr.order"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_template_dtor_body.cppm"]
*/
#include <type_traits>
import semantic_template_dtor_body;

static_assert(std::is_trivially_destructible_v<Tracked<char>>);
static_assert(!std::is_trivially_destructible_v<Tracked<int>>);

constexpr int test_raii() {
  int total = 10;
  {
    Guard<int> g(&total, 32);
  }
  int log = 0;
  {
    Tracked<int> ti(&log);
    (void)ti;
  }
  return (total == 42 && log == int(sizeof(int))) ? 0 : 1;
}

static_assert(test_raii() == 0);

int main() { return test_raii(); }
