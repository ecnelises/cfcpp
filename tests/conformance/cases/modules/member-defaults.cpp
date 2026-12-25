/* cf-test
purpose = "Import constant default member initializers on aggregates, unions, and aggregate class templates, including lazy instantiation and CTAD."
clauses = ["module.import", "class.mem", "temp.inst", "dcl.init.aggr"]
mode = "run"
result = 42
units = ["units/defaults.cppm"]
*/
#include <type_traits>
import defaults;

struct NoDefault {
  int v;
  NoDefault(int x) : v(x) {}
};

static_assert(!std::is_trivially_default_constructible_v<cfg::Config>);
static_assert(!std::is_trivially_default_constructible_v<cfg::Cell<int>>);

constexpr cfg::Config base_cfg{};
static_assert(base_cfg.base == 20 && base_cfg.flag == 5 &&
              base_cfg.weights[0] == 1 && base_cfg.weights[1] == 2 &&
              base_cfg.pair.a == 10 && base_cfg.pair.b == 4 &&
              base_cfg.link == nullptr);

int main() {
  cfg::Config c{};
  cfg::Config partial{.base = 10};
#if __cplusplus < 202400L
  cfg::Choice ch{};
  cfg::Slot<int> sl{42};
  bool union_ok = ch.value == 42 && sl.active == 42;
#else
  // Under N5050 without CWG 3189, a non-trivial default constructor deletes
  // the union's implicitly-declared destructor.
  bool union_ok = true;
#endif
  cfg::Cell<int> ci{10};
  cfg::Cell deduced{10};
  cfg::Lazy<NoDefault> lazy{NoDefault{36}};
  bool ok = (c.base + c.flag + c.weights[0] + c.weights[1] + c.pair.a +
             c.pair.b) == 42 &&
            partial.base == 10 && partial.flag == 5 && union_ok &&
            ci.count == 6 && ci.tag == 5 && deduced.count == 6 &&
            lazy.value.v == 36 && lazy.code == 42;
  return ok ? 42 : 1;
}
