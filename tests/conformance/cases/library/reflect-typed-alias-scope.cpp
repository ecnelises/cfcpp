/* cf-test
purpose = "The defaulted argument belongs to the alias even when only its target uses a different parameter order."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, class U> struct Holder { U n; };
template<class X, class Y = const X> using Pair = Holder<Y *, X>;
constexpr auto p = substitute(^^Pair, {^^int});
static_assert(template_of(p) == ^^Pair);
static_assert(template_of(dealias(p)) == ^^Holder);
static_assert(template_arguments_of(p)[1] == ^^const int);
static_assert(template_arguments_of(dealias(p))[0] == ^^const int *);
int main() { typename [:p:] v{42}; return v.n; }
