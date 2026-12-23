/* cf-test
purpose = "Use unreachable_sentinel without inventing a size"
clauses = ["range.iota.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  auto s = v::iota(10);
  static_assert(!r::sized_range<decltype(s)>);
  static_assert(std::same_as<decltype(s.end()), std::unreachable_sentinel_t>);
  return s[32];
}
