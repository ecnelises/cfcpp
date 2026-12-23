/* cf-test
purpose = "The compile-time prefix count still respects the actual dynamic size."
clauses = ["span.sub"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <span>
int main() {
  int a[2]{};
  std::span<int> s(a);
  auto z = s.first<3>(); // cf-fail
  return z.size();
}
