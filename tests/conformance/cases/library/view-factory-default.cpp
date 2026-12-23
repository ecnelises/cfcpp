/* cf-test
purpose = "Value initialize the integer in a default single view"
clauses = ["range.single.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  r::single_view<int> v;
  return v.front() + 42;
}
