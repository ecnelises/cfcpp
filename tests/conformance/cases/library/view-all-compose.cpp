/* cf-test
purpose = "Compose two range closures before applying either"
clauses = ["range.adaptor.object"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{40, 2};
  auto both = std::views::all | std::views::all;
  auto s = a | both;
  return s.front() + s.size();
}
