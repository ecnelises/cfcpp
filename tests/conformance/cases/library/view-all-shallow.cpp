/* cf-test
purpose = "Modify an lvalue vector through a shallow const wrapper"
clauses = ["range.ref.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
#include <vector>
int main() {
  std::vector<int> a{40, 2};
  const auto s = a | std::views::all;
  s[0] += s[1];
  return a.front();
}
