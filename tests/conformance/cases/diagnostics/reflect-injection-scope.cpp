/* cf-test
purpose = "A consteval block in a different class scope cannot inject a definition for a namespace class"
clauses = ["expr.const.reflect", "meta.reflection.define.aggregate"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
struct Item;
struct Other {
  consteval { // cf-fail
    std::meta::define_aggregate(^^Item, {});
  }
};
