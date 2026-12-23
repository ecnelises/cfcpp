/* cf-test
purpose = "Reconstruct a common sequence from two iterators"
clauses = ["range.iota.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
using R = r::iota_view<unsigned, unsigned>;
int main() {
  R s(37, 42);
  R t(s.begin() + 2, s.end());
  return t.front() + t.size();
}
