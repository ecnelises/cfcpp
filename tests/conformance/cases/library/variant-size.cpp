/* cf-test
purpose = "Size and const-qualified alternative types reflect the complete type list"
clauses = ["variant.helper"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
using V = std::variant<int, long, char>;
static_assert(std::variant_size_v<V> == 3);
static_assert(
    std::is_same_v<std::variant_alternative_t<2, const V>, const char>);
int main() { return 42; }
