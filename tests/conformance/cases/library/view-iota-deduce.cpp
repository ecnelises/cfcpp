/* cf-test
purpose = "Deduce bounded and unbounded iota_view types"
clauses = ["range.iota.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  r::iota_view s(40, 42);
  r::iota_view t(38);
  return s.size() + t[2];
}
