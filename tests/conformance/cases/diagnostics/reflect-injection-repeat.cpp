/* cf-test
purpose = "Detect duplicate definitions even before the first definition has become visible"
clauses = ["expr.const.reflect", "meta.reflection.define.aggregate"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
struct Item;
consteval { // cf-fail
  std::meta::define_aggregate(^^Item, {});
  std::meta::define_aggregate(^^Item, {});
}
