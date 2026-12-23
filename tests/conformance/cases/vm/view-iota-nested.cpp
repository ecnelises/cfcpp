/* cf-test
purpose = "Trace an overflowing increment through the next adaptor to its caller"
clauses = ["expr.pre","range.iter.ops","range.iota.iterator"]
mode = "vm-ub"
code = "E.vm.ub.overflow"
*/
#include <ranges>
int main() {
  auto s = std::views::iota(2147483647);
  return *std::ranges::next(s.begin()); // cf-fail
}
