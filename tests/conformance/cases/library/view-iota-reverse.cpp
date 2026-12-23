/* cf-test
purpose = "Use the bidirectional iterator through a reverse adaptor"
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
  return *r::rbegin(s);
}
