/* cf-test
purpose = "A reflection is itself a structural value"
clauses = ["meta.reflection.result"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto a = reflect_constant(^^int);
static_assert([:a:] == ^^int);
int main() { return 42; }
