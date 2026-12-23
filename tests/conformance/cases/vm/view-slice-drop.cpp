/* cf-test
purpose = "A negative count violates the precondition of drop"
clauses = ["range.drop.view"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <ranges>
int main() {
  int a[]{42, 2};
  auto v = std::views::drop(a, -1); // cf-fail
  return *v.begin();
}
