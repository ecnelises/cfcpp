/* cf-test
purpose = "Postincrement and postdecrement return the original cursor"
clauses = ["range.iota.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  auto s = v::iota(40, 43);
  auto it = s.begin();
  auto a = it++;
  auto b = it--;
  return *a + (*b - *it) + 1;
}
