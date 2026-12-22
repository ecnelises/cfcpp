/* cf-test
purpose = "A variant hash is disabled when any alternative lacks a hash specialization"
clauses = ["variant.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <variant>
struct X {};
using V = std::variant<int, std::monostate>;
static_assert(
    !std::is_default_constructible_v<std::hash<std::variant<int, X>>>);
int main() {
  V v = 42;
  auto h = std::hash<V>{};
  return h(v) == h(V{42}) ? 42 : 1;
}
