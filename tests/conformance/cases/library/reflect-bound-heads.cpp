/* cf-test
purpose = "Distinguish overloads with identical bodies and different template-head constraints."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.over.link", "temp.constr.atomic"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> requires (sizeof(T) == 1) int f(T) { return 21; }
template<class T> requires (sizeof(T) != 1) int f(T) { return 21; }
constexpr auto a = template_of(^^f<char>);
constexpr auto b = template_of(^^f<int>);
static_assert(a != b);
static_assert(!can_substitute(a, {^^int}));
static_assert(!can_substitute(b, {^^char}));
int main() { return f('x') + f(1); }
