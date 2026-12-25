/* cf-test
purpose = "Do not skip over an incomplete tail with an oversized positive random-access jump."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{42, 0, 1};
  auto v = std::views::stride(a, 2);
  auto i = v.begin();
  i += 3; // cf-fail
  return 0;
}
