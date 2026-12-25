/* cf-test
purpose = "Use a dependent default in a trailing constraint without instantiating a call."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.constr.atomic"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, int N = sizeof(T)>
constexpr int value() requires (N > 1) { return N; }
static_assert(!can_substitute(^^value, {^^char}));
static_assert(can_substitute(^^value, {^^int}));
constexpr auto r = substitute(^^value, {^^char, reflect_constant(42)});
static_assert(r == ^^value<char, 42>);
int main() { return [:r:](); }
