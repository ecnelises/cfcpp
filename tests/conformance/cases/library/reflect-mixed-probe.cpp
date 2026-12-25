/* cf-test
purpose = "A rejected kind, nonconstant argument or constraint leaves no invalid variable or alias specialization in the cache."
clauses = ["meta.reflection.substitute", "temp.arg.nontype", "temp.constr"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, T N> requires (N > 0) inline constexpr T count = N;
template<class T, T N> requires (N > 0) using Keep = T;
int current = 42;
static_assert(!can_substitute(^^Keep, {^^int, ^^int}));
static_assert(!can_substitute(^^Keep, {^^int, ^^current}));
static_assert(!can_substitute(^^Keep, {reflect_constant(1), ^^int}));
static_assert(!can_substitute(^^count, {^^int, reflect_constant(0)}));
static_assert(!can_substitute(^^count, {^^int, ^^current}));
constexpr auto r = substitute(^^count, {^^int, reflect_constant(42)});
static_assert(r == ^^count<int, 42>);
int main() { return [:r:]; }
