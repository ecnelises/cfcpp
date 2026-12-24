/* cf-test
purpose = "Retain the initial state of an annotated object through placement new."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
#include <new>
int main() {
  int n [[indeterminate]];
  int *p = new (&n) int;
  return *p; // cf-fail
}
