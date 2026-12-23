/* cf-test
purpose = "Do not bind a const ref_view directly to a temporary owner"
clauses = ["range.ref.view"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <ranges>
namespace r = std::ranges;
#include <vector>
int main() {
  r::ref_view<const std::vector<int>> s(std::vector<int>{1}); // cf-fail
  return 0;
}
