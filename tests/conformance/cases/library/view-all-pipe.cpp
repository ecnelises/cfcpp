/* cf-test
purpose = "Pipe an array lvalue into the all adaptor"
clauses = ["range.adaptor.object","range.all"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{40, 2};
  auto s = a | std::views::all;
  return s.front() + s.size();
}
