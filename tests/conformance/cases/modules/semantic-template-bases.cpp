/* cf-test
purpose = "Preserve concrete, dependent, template-id, multiple, private, empty, and virtual base classes on semantic class templates (including aggregate CTAD and access control)."
clauses = ["class.derived", "temp.class", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_bases.cppm"]
*/
import semantic_template_bases;

static_assert(sizeof(WrapBase<EmptyBase>) == sizeof(int));

constexpr WithBase wb{{10}, 32};
static_assert(wb.b + wb.v == 42);

constexpr DerivedPair<int, 2> dp{{}, {{5}, 7}, {10, 20}};
static_assert(dp.b + dp.v + dp.tail[0] + dp.tail[1] == 42);

int main() {
  WrapBase<EmptyBase> wrap{};
  wrap.tag = 42;
  SecretBase<int> sec{};
  sec.v = 12;
  VDiamond<int> d{};
  d.b = 10;
  d.x = 5;
  d.y = 7;
  d.z = 8;
  if (wrap.tag != 42 || d.b + d.x + d.y + d.z + sec.v != 42)
    return 1;
  return wb.b + wb.v;
}
