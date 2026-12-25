/* cf-test
purpose = "Constrained reflected aliases retain the default value computed from an earlier argument."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.alias", "temp.constr", "temp.param"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, int N> struct Row { T value[N]; };
template<class T, int N, int M = N + 2> requires (N > 0)
using Buffer = Row<T, M>;
static_assert(!can_substitute(^^Buffer, {^^int, reflect_constant(0)}));
constexpr auto r = substitute(^^Buffer, {^^char, reflect_constant(40)});
static_assert(r == ^^Buffer<char, 40, 42>);
static_assert(dealias(r) == ^^Row<char, 42>);
static_assert(template_arguments_of(r)[2] == reflect_constant(42));
int main() { return sizeof(typename [:r:]); }
