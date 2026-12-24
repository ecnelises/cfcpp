/* cf-test
purpose = "Compute a common type from an array of reflections"
clauses = ["meta.reflection.traits", "meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto a = std::array{^^int, ^^float};
static_assert(reflection_range<decltype(a)>);
static_assert(common_type(a) == ^^float);
int main() { return 42; }
