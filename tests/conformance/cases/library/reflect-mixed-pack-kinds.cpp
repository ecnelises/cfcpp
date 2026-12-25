/* cf-test
purpose = "Reject a wrong kind in the middle of either a value pack or a type pack and accept a subsequent well-formed query."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.variadic", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<int N, class... T> struct Types {};
template<class T, T... N> struct Values {};
static_assert(!can_substitute(^^Values, {^^int, reflect_constant(1), ^^int, reflect_constant(2)}));
static_assert(!can_substitute(^^Types, {reflect_constant(1), ^^int, reflect_constant(2), ^^long}));
constexpr auto r = substitute(^^Types, {reflect_constant(42), ^^int, ^^long});
static_assert(r == ^^Types<42, int, long>);
constexpr auto n = template_arguments_of(r)[0];
int main() { return [:n:]; }
