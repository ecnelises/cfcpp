/* cf-test
purpose = "Reject using a staged define_aggregate class as a complete member type before its consteval block commits"
clauses = ["expr.const.reflect", "meta.reflection.define.aggregate"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct First;
struct Second;
consteval { // cf-fail
  define_aggregate(^^First, {data_member_spec(^^int, {.name = "x"})});
  define_aggregate(^^Second, {data_member_spec(^^First, {.name = "first"})});
}
