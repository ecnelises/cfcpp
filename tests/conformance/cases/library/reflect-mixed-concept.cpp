/* cf-test
purpose = "Reflect both outcomes of a concept with converted constant arguments."
clauses = ["meta.reflection.substitute", "temp.constr", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, int Limit> concept Fits = (sizeof(T) <= Limit);
constexpr auto yes = substitute(^^Fits, {^^int, reflect_constant(4)});
constexpr auto no = substitute(^^Fits, {^^int, reflect_constant(1)});
static_assert(yes == reflect_constant(true) && no == reflect_constant(false));
static_assert(can_substitute(^^Fits, {^^int, reflect_constant(1)}));
static_assert(!can_substitute(^^Fits, {^^int, ^^char}));
int main() { return [:yes:] ? 42 : 0; }
