/* cf-test
purpose = "A zero stride violates the constructor precondition."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{42};
  auto v = std::views::stride(a, 0); // cf-fail
  return *v.begin();
}
