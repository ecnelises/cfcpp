/* cf-test
purpose = "Assign a closure that captures by value through a single view"
clauses = ["range.single.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int n = 42;
  auto make = [n](int x) { return n + x; };
  auto a = std::views::single(make);
  auto b = a;
  b = a;
  return b.front()(0);
}
