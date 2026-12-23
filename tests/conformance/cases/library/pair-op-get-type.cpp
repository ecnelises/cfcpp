/* cf-test
purpose = "Type-based get preserves the reference category"
clauses = ["pair.astuple"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair<int, long> a(40, 2L);
  static_assert(std::is_same_v<decltype(std::get<int>(std::move(a))), int &&>);
  return std::get<int>(a) + std::get<long>(a);
}
