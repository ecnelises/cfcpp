/* cf-test
purpose = "Reflection on an exported namespace does not expose private type aliases by name."
clauses = ["expr.reflect", "module.import", "module.reach"]
mode = "diagnose"
code = "E.reflect.name"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/alias_origin.cppm", "units/alias_forward.cppm"]
*/
#include <meta>
import alias_forward;
using namespace std::meta;
constexpr auto bad = ^^numbers::Hidden; // cf-fail
