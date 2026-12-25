/* cf-test
purpose = "A substituted alias collapses references after binding a prior type argument."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, class U = T &&> using R = U &;
constexpr auto p = substitute(^^R, {^^int &});
static_assert(dealias(p) == ^^int &);
static_assert(template_arguments_of(p)[1] == ^^int &);
int main() { int n = 42; typename [:p:] x = n; return x; }
