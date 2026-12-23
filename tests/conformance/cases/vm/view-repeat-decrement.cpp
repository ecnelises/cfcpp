/* cf-test
purpose = "A bounded iterator cannot decrement its initial position"
clauses = ["range.repeat.iterator"]
mode = "vm-ub"
years = [23,26]
code = "E.vm.ub.precondition"
*/
#include <ranges>
int main() {
  auto v = std::views::repeat(42, 2);
  auto i = v.begin();
  --i; // cf-fail
  return 0;
}
