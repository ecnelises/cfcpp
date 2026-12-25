/* cf-test
purpose = "A zero group size violates the precondition for a forward range."
clauses = ["range.chunk.overview", "range.chunk.view.fwd"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{1,2};
  auto v = std::views::chunk(a, 0); // cf-fail
  return v.size();
}
