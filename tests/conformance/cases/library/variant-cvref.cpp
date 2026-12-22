/* cf-test
purpose = "Get preserves const rvalues and scalar alternatives admit trivial copying"
clauses = ["variant.get","variant.variant"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
using V = std::variant<int, long>;
static_assert(
    std::is_same_v<decltype(std::get<int>(std::declval<const V &&>())),
                   const int &&>);
static_assert(std::is_trivially_copyable_v<V>);
int main() { return 42; }
