/* cf-test
purpose = "A pointer into a literal differs from a named character array"
clauses = ["meta.string.literal"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr char a[] = "Hello";
static_assert(std::is_string_literal("alpha" + 1));
static_assert(!std::is_string_literal(a));
static_assert(!std::is_string_literal((const char *)nullptr));
int main() { return 42; }
