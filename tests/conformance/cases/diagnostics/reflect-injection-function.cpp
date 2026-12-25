/* cf-test
purpose = "An intervening function parameter scope prevents a nested consteval block from defining a namespace class"
clauses = ["expr.const.reflect", "meta.reflection.define.aggregate"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
struct Item;
void f() {
  consteval { // cf-fail
    std::meta::define_aggregate(^^Item, {});
  }
}
