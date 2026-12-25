/* cf-test
purpose = "Reject a zero width at construction."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{1};
  auto v = std::views::slide(a, 0); // cf-fail
  return v.size();
}
