/* cf-test
purpose = "Keep exception specifications on reflected function types"
clauses = ["meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr int f(int n) noexcept { return n; }
static_assert(is_function(^^f));
static_assert(is_noexcept(^^f));
static_assert(return_type_of(^^f) == ^^int);
static_assert(type_of(^^f) == ^^int(int) noexcept);
int main() { return 42; }
