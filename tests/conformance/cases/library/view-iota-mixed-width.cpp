/* cf-test
purpose = "Traverse a sequence with distinct signed counter and bound types"
clauses = ["range.iota.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  auto s = v::iota(-2, 40L);
  static_assert(!r::common_range<decltype(s)>);
  int n = 0;
  for (auto x : s)
    ++n;
  return n;
}
