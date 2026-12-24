/* cf-test
purpose = "Apply a noexcept function to reflected tuple elements"
clauses = ["meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
#include <tuple>
using F = int(int, int) noexcept;
using T = std::tuple<long, long>;
static_assert(is_applicable_type(^^F, ^^T));
static_assert(is_nothrow_applicable_type(^^F, ^^T));
static_assert(apply_result(^^F, ^^T) == ^^int);
int main() { return 42; }
