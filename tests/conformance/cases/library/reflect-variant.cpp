/* cf-test
purpose = "Inspect the alternatives of a variant"
clauses = ["meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
#include <variant>
using T = std::variant<int, float>;
static_assert(variant_size(^^T) == 2);
static_assert(variant_alternative(1, ^^T) == ^^float);
int main() { return 42; }
