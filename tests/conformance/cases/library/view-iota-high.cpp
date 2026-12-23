/* cf-test
purpose = "Subtract close unsigned endpoints near their maximum"
clauses = ["range.iota.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
int main() {
  auto s = v::iota(4294967253u, 4294967295u);
  auto e = s.end();
  return e - s.begin();
}
