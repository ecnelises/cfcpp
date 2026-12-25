/* cf-test
purpose = "Round-trip public non-virtual base classes (including EBO) and non-aggregate structural classes with constexpr constructors and out-of-line member functions through semantic module interfaces."
clauses = ["module.interface", "temp.arg.nontype", "class.derived"]
mode = "run"
result = 42
units = ["units/structural_nonagg_templates.cppm"]
*/
import structural_nonagg_templates;
static_assert(sizeof(NonAgg) == 3 * sizeof(int));
int main() {
  NonAgg a{18, 22};
  Box40 b{};
  if (a.base_x != 18 || a.y != 22)
    return 1;
  return a.sum() + b.extra;
}
