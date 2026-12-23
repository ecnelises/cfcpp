/* cf-test
purpose = "Apply a negative offset to an unsigned counter and compute a negative distance"
clauses = ["range.iota.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  auto s = v::iota(38u, 45u);
  auto i = s.end();
  i += -3;
  auto j = i + 1;
  return *j + (i - j);
}
