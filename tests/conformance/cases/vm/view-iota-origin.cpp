/* cf-test
purpose = "Identify the user call that violates the ordered bound precondition"
clauses = ["range.iota.view"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <ranges>
int main() {
  auto s = std::views::iota(2, 1); // cf-fail
  return s.size();
}
