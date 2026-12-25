/* cf-test
purpose = "Convert each reflected value to the declared pack element type before comparing the specialization."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.arg.nontype", "temp.variadic"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, T... Ns> struct Row {
  static constexpr T total = (T{} + ... + Ns);
};
constexpr auto r = substitute(^^Row, {^^int, reflect_constant(20u), reflect_constant(short(22))});
static_assert(r == ^^Row<int, 20, 22>);
static_assert(template_arguments_of(r)[1] == reflect_constant(20));
static_assert(template_arguments_of(r)[2] == reflect_constant(22));
static_assert(substitute(^^Row, {^^int}) == ^^Row<int>);
using Result = [:r:];
int main() { return Result::total; }
