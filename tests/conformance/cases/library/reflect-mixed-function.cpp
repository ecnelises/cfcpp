/* cf-test
purpose = "A constant argument of function reference type reflects the function itself."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
int twice(int n) { return n * 2; }
template<int (&F)(int)> struct Apply { static int call(int n) { return F(n); } };
constexpr auto r = substitute(^^Apply, {^^twice});
static_assert(r == ^^Apply<twice>);
constexpr auto f = template_arguments_of(r)[0];
static_assert(f == ^^twice && f == reflect_function(twice));
int main() { return [:f:](21); }
