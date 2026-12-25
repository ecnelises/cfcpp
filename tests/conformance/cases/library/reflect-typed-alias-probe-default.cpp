/* cf-test
purpose = "Probe an invalid default of an alias and retry with a supplied argument."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, class U = T &> using Ref = U;
static_assert(!can_substitute(^^Ref, {^^void}));
static_assert(can_substitute(^^Ref, {^^void, ^^int}));
constexpr auto p = substitute(^^Ref, {^^void, ^^int});
static_assert(template_arguments_of(p)[0] == ^^void);
static_assert(dealias(p) == ^^int);
int main() { return 42; }
