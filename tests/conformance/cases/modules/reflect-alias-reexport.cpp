/* cf-test
purpose = "Identify an exported alias and its fundamental target through a re-export."
clauses = ["expr.reflect", "meta.reflection.queries", "module.import", "module.reach"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/alias_origin.cppm", "units/alias_forward.cppm"]
*/
#include <meta>
import alias_forward;
using namespace std::meta;
constexpr auto r = ^^numbers::Index;
static_assert(is_type_alias(r) && dealias(r) == ^^int);
static_assert(identifier_of(r) == "Index");
int main() { typename [:r:] n = 21; return numbers::twice(n); }
