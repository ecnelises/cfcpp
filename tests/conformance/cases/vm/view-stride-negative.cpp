/* cf-test
purpose = "Negative stride distances violate the positive-width precondition."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{42};
  auto v = a | std::views::stride(-1); // cf-fail
  return *v.begin();
}
