/* cf-test
purpose = "A negative width violates the constructor precondition."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{1};
  auto v = a | std::views::slide(-1); // cf-fail
  return v.size();
}
