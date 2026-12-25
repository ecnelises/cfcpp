/* cf-test
purpose = "A reflected pointer retains its object identity through a constant parameter while an integral value is not a pointer argument."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
int first = 0, second = 42;
template<int *P> struct Address {};
constexpr auto r = substitute(^^Address, {reflect_constant(&second)});
static_assert(!can_substitute(^^Address, {reflect_constant(5)}));
static_assert(r == ^^Address<&second>);
constexpr auto p = template_arguments_of(r)[0];
static_assert(p == reflect_constant(&second));
int main() { return *[:p:]; }
