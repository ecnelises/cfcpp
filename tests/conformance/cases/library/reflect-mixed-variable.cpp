/* cf-test
purpose = "A cached variable template keeps the converted and defaulted arguments seen through its reflection."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.arg.nontype", "temp.param"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, T N, T D = N + 1> inline T answer = D + 1;
int &saved = answer<int, 40>;
constexpr auto r = substitute(^^answer, {^^int, reflect_constant(40L)});
static_assert(r == ^^answer<int, 40> && template_of(r) == ^^answer);
static_assert(template_arguments_of(r)[1] == reflect_constant(40));
static_assert(template_arguments_of(r)[2] == reflect_constant(41));
int main() { return &[:r:] == &saved ? saved : 1; }
