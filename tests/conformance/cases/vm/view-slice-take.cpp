/* cf-test
purpose = "A negative count violates the precondition of take"
clauses = ["range.take.view"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <ranges>
int main() {
  int a[]{42, 2};
  auto v = std::views::take(a, -1); // cf-fail
  return *v.begin();
}
