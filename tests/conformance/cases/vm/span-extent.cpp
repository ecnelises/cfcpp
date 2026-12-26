/* cf-test
purpose = "A pointer count must agree with a fixed extent."
clauses = ["span.cons"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <span>
int main() {
  int a[2]{};
  std::span<int, 3> s(a, 2); // cf-fail
  return s[0];
}
