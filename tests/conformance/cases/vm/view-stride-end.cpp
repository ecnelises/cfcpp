/* cf-test
purpose = "A stride end iterator cannot be incremented."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{42};
  auto v = std::views::stride(a, 2);
  auto i = v.end();
  ++i; // cf-fail
  return 0;
}
