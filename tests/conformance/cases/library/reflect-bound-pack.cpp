/* cf-test
purpose = "Bind a value pack to a resolved function specialization and reject a type in its place."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.variadic"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, T... N> constexpr T sum() { return (N + ... + T{}); }
static_assert(!can_substitute(^^sum, {^^int, ^^long}));
constexpr auto r = substitute(^^sum, {^^int, reflect_constant(10), reflect_constant(32u)});
static_assert(template_arguments_of(r).size() == 3);
static_assert(template_arguments_of(r)[2] == reflect_constant(32));
static_assert(template_of(r) == ^^sum);
constexpr auto empty = substitute(^^sum, {^^int});
static_assert([:empty:]() == 0);
int main() { return [:r:](); }
