/* cf-test
purpose = "Hashing an engaged optional of a const type gives the contained value hash"
clauses = ["optional.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <optional>
struct X {};
static_assert(!std::is_default_constructible_v<std::hash<std::optional<X>>>);
int main() {
  std::optional<const int> v = 42;
  return std::hash<decltype(v)>{}(v) == std::hash<int>{}(42) ? 42 : 1;
}
