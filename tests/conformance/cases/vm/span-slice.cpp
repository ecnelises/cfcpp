/* cf-test
purpose = "A runtime slice cannot extend past the parent view."
clauses = ["span.sub"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <span>
int main() {
  int a[2]{};
  std::span<int> s(a);
  auto z = s.subspan(1, 2); // cf-fail
  return z[0];
}
