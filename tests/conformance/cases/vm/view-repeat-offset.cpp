/* cf-test
purpose = "The most negative signed difference is checked without negating it"
clauses = ["range.repeat.iterator"]
mode = "vm-ub"
years = [23,26]
code = "E.vm.ub.precondition"
*/
#include <ranges>
int main() {
  auto v = std::views::repeat(42, 1);
  auto i = v.begin();
  i += (-2147483647 - 1); // cf-fail
  return 0;
}
