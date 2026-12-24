/* cf-test
purpose = "Inspect a named parameter with a default argument"
clauses = ["meta.reflection.queries", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
int f(int a, char b = 'x');
constexpr auto p = parameters_of(^^f)[1];
static_assert(is_function_parameter(p));
static_assert(type_of(p) == ^^char);
static_assert(identifier_of(p) == "b");
static_assert(has_default_argument(p));
static_assert(parent_of(p) == ^^f);
int main() { return 42; }
