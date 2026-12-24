/* cf-test
purpose = "Reflection and library type ordering agree"
clauses = ["meta.reflection.traits", "compare.type"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
static_assert(type_order(^^int, ^^int) == 0);
static_assert(type_order(^^double, ^^int) == std::type_order_v<double, int>);
int main() { return 42; }
