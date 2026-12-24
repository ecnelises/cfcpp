/* cf-test
purpose = "Read a reflected constexpr variable"
clauses = ["meta.reflection.result", "meta.reflection.extract"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr int x = 42;
static_assert(constant_of(^^x) == reflect_constant(42));
static_assert(extract<int>(^^x) == 42);
int main() { return 42; }
