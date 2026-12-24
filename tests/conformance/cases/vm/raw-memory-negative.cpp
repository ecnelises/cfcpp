/* cf-test
purpose = "Diagnose a negative count on conversion to a counted range."
clauses = ["uninitialized.fill", "counted.iter.const"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
int main() {
  int a = 0;
  std::ranges::uninitialized_fill_n(&a, -1, 42); // cf-fail
  return a;
}
