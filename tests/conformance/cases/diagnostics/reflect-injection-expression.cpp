/* cf-test
purpose = "Reject declaration injection by a constant initializer outside a consteval block"
clauses = ["expr.const.core", "expr.const.reflect", "meta.reflection.define.aggregate"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Item;
constexpr auto result =
    define_aggregate(^^Item, {data_member_spec(^^int, {.name = u8"值"})}); // cf-fail
