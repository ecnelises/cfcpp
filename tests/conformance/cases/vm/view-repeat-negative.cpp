/* cf-test
purpose = "A bounded view requires a nonnegative repetition count"
clauses = ["range.repeat.view"]
mode = "vm-ub"
years = [23,26]
code = "E.vm.ub.precondition"
*/
#include <ranges>
int main() {
  auto v = std::views::repeat(42, -1); // cf-fail
  return v.size();
}
