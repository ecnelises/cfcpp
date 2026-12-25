/* cf-test
purpose = "Keep the alias template and its defaulted arguments after reflecting a scalar target."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, class U = T *> using Pointer = U;
constexpr auto p = substitute(^^Pointer, {^^int});
static_assert(is_type_alias(p) && p == ^^Pointer<int, int *>);
static_assert(template_of(p) == ^^Pointer);
static_assert(template_arguments_of(p)[0] == ^^int);
static_assert(template_arguments_of(p)[1] == ^^int *);
static_assert(dealias(p) == ^^int *);
int main() { int n = 42; typename [:p:] ptr = &n; return *ptr; }
