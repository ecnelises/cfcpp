/* cf-test
purpose = "Report a direct increment past the signed limit at its call site"
clauses = ["expr.pre","range.iota.iterator"]
mode = "vm-ub"
code = "E.vm.ub.overflow"
*/
#include <ranges>
int main() {
  auto s = std::views::iota(2147483647);
  auto i = s.begin();
  ++i; // cf-fail
  return *i;
}
