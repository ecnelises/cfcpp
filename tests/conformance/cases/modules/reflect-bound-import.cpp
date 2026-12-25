/* cf-test
purpose = "Bind the saved exported template to an injected aggregate after a second exported overload."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "module.import", "module.reach", "meta.reflection.define.aggregate", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/generated.cppm", "units/bound_bridge.cppm"]
*/
#include <meta>
import bound_bridge;
using namespace std::meta;
static_assert(!can_substitute(reader, {^^Row, reflect_constant(0)}));
constexpr auto r = substitute(reader, {^^Row, reflect_constant(1u)});
static_assert(template_of(r) == reader);
static_assert(template_arguments_of(r)[0] == ^^Row);
static_assert(template_arguments_of(r)[1] == reflect_constant(1));
static_assert(template_arguments_of(r)[2] == reflect_constant(2));
int main() { return [:r:](Row{19, 20}); }
