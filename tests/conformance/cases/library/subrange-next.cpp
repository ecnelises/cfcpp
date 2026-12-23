/* cf-test
purpose = "Advance a temporary subrange using its rvalue overload"
clauses = ["range.subrange.access"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{1, 40, 2};
  r::subrange s(a, a + 3);
  auto n = std::move(s).next();
  return n.front() + n.size();
}
