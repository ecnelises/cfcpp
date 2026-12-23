/* cf-test
purpose = "Measure distances when both signed endpoints are negative"
clauses = ["range.iota.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  auto s = v::iota(-43, -1);
  auto b = s.begin(), e = s.end();
  if (e - b != 42 || b - e != -42 || !(b < e))
    return 1;
  return s.size();
}
