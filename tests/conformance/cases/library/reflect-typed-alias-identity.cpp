/* cf-test
purpose = "Unrelated alias templates for the same type have distinct reflected identities."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> using First = T;
template<class T> using Second = T;
constexpr auto a = substitute(^^First, {^^int});
constexpr auto b = substitute(^^Second, {^^int});
static_assert(a != b && dealias(a) == dealias(b));
static_assert(template_of(a) == ^^First && template_of(b) == ^^Second);
int main() { typename [:a:] n = 21; typename [:b:] m = 21; return n + m; }
