/* cf-test
purpose = "Bind a function reference as a template argument to a different function."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
int twice(int x) { return x + x; }
template<int (&F)(int)> int call(int x) { return F(x); }
constexpr auto r = substitute(^^call, {^^twice});
static_assert(template_arguments_of(r)[0] == ^^twice);
static_assert(r == ^^call<twice>);
int main() { return [:r:](21); }
