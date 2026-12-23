/* cf-test
purpose = "Reconstruct a sequence with the unreachable sentinel"
clauses = ["range.iota.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  using R = r::iota_view<int>;
  R s(40);
  R t(s.begin() + 2, s.end());
  return t.front();
}
