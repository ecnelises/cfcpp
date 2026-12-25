/* cf-test
purpose = "Keep the selected function's fallback arguments and converted value on a cache hit."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.param"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, int N, int Extra = N + 1>
constexpr int add(T n) { return n + Extra; }
constexpr auto r = substitute(^^add, {^^int, reflect_constant(20u)});
static_assert(r == ^^add<int, 20, 21>);
constexpr auto s = substitute(^^add, {^^int, reflect_constant(20)});
static_assert(s == r && template_of(s) == ^^add);
static_assert(template_arguments_of(s)[0] == ^^int);
static_assert(template_arguments_of(s)[1] == reflect_constant(20));
static_assert(template_arguments_of(s)[2] == reflect_constant(21));
int main() { return [:s:](21); }
