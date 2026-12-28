/* cf-test
purpose = "Round-trip public non-virtual base classes (including EBO) and non-aggregate structural classes with constexpr constructors and out-of-line member functions through semantic module interfaces."
clauses = ["module.interface", "temp.arg.nontype", "class.derived"]
mode = "run"
result = 42
units = ["units/structural_nonagg_templates.cppm"]
*/
import structural_nonagg_templates;
// EmptyTag shares BaseVal's address on Microsoft x64 and on the
// Itanium ABI reference compilers. The private layout reserves a byte.
#if defined(__CFCPP__) && !defined(__CFCPP_MSVC_ABI__)
static_assert(sizeof(NonAgg) == 3 * sizeof(int));
constexpr bool share_base = false;
#else
static_assert(sizeof(NonAgg) == 2 * sizeof(int));
constexpr bool share_base = true;
#endif
int main() {
  NonAgg a{18, 22};
  Box40 b{};
  void *tag = static_cast<EmptyTag *>(&a);
  void *base = static_cast<BaseVal *>(&a);
  if (tag != &a || (tag == base) != share_base || base != &a.base_x)
    return 2;
  if (a.base_x != 18 || a.y != 22)
    return 1;
  return a.sum() + b.extra;
}
