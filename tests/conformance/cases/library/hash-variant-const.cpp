/* cf-test
purpose = "Hashing a variant uses the unqualified alternative even if it is const"
clauses = ["variant.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <variant>
using V = std::variant<const int, double>;
static_assert(std::is_default_constructible_v<std::hash<V>>);
int main() {
  V a(42);
  return std::hash<V>{}(a) == std::hash<V>{}(a) ? 42 : 1;
}
