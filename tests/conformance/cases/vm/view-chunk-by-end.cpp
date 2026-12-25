/* cf-test
purpose = "Dereferencing a past-the-end chunk iterator violates its precondition."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{1, 2};
  auto v = a | std::views::chunk_by([](int x, int y) { return x == y; });
  auto group = *v.end(); // cf-fail
  return group.size();
}
