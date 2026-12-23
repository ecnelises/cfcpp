/* cf-test
purpose = "A negative count violates the precondition of counted"
clauses = ["range.counted"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <ranges>
int main() {
  int a[]{42, 2};
  auto v = std::views::counted(a + 0, -1); // cf-fail
  return *v.begin();
}
