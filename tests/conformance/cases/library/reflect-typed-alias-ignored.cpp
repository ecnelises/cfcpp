/* cf-test
purpose = "Distinct arguments identify specializations of an alias whose result ignores its first parameter."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, class U = int> using Fixed = U;
constexpr auto a = substitute(^^Fixed, {^^int});
constexpr auto b = substitute(^^Fixed, {^^char});
static_assert(a != b && dealias(a) == dealias(b));
static_assert(template_arguments_of(b)[0] == ^^char);
int main() { typename [:a:] n = 42; return n; }
