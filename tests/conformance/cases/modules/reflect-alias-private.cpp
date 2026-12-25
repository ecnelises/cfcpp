/* cf-test
purpose = "A locally declared public alias remains usable when its underlying alias was imported privately."
clauses = ["expr.reflect", "meta.reflection.queries", "module.import", "module.reach"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/alias_origin.cppm", "units/alias_private.cppm"]
*/
#include <meta>
import alias_private;
using namespace std::meta;
constexpr auto r = ^^numbers::Public;
static_assert(is_type_alias(r) && dealias(r) == ^^int);
int main() { typename [:r:] n = 21; return numbers::twice(n); }
