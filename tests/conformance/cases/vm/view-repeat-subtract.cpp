/* cf-test
purpose = "An unsigned repetition index cannot move before the start"
clauses = ["range.repeat.iterator"]
mode = "vm-ub"
years = [23,26]
code = "E.vm.ub.precondition"
*/
#include <ranges>
int main() {
  auto v = std::views::repeat(42, 1u);
  auto i = v.begin();
  i -= 1; // cf-fail
  return 0;
}
