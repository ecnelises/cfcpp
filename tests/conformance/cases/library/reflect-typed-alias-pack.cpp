/* cf-test
purpose = "An alias template preserves expanded argument identity and order even for unused packs."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, class... Unused> using First = T;
constexpr auto a = substitute(^^First, {^^int, ^^char, ^^long});
static_assert(a == ^^First<int, char, long>);
static_assert(dealias(a) == ^^int);
static_assert(template_arguments_of(a)[2] == ^^long);
int main() { return 42; }
