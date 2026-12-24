/* cf-test
purpose = "Reflect a function through a reference parameter"
clauses = ["meta.reflection.result"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr int f(int n) { return n + 1; }
static_assert(reflect_function(f) == ^^f);
int main() { return 42; }
