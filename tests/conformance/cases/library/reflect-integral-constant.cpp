/* cf-test
purpose = "Build an integral constant from a reflected integer"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto r =
    substitute(^^std::integral_constant, {^^int, reflect_constant(42)});
static_assert(r == ^^std::integral_constant<int, 42>);
int main() { return [:r:] ::value; }
