/* cf-test
purpose = "Reflection completes the defaulted arguments left to right and exposes each type in the full list."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "meta.reflection.result", "temp.arg", "temp.param"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, class U = T *, class V = const U> struct Box { U value; };
constexpr auto id = substitute(^^Box, {^^int});
static_assert(id == ^^Box<int, int *, int *const>);
static_assert(template_arguments_of(id)[1] == ^^int *);
static_assert(template_arguments_of(id)[2] == ^^int *const);
using R = [:id:];
int main() { int i = 42; return *R{&i}.value; }
