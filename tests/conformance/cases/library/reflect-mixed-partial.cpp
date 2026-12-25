/* cf-test
purpose = "Reflected arguments select a variable partial specialization while retaining the primary template and its parameter order."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.spec.partial", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, int N> inline constexpr int result = 0;
template<class T, int N> inline constexpr int result<T *, N> = N;
constexpr auto r = substitute(^^result, {^^int *, reflect_constant(42)});
static_assert(r == ^^result<int *, 42>);
static_assert(template_of(r) == ^^result);
static_assert(template_arguments_of(r)[0] == ^^int *);
static_assert(template_arguments_of(r)[1] == reflect_constant(42));
int main() { return [:r:]; }
