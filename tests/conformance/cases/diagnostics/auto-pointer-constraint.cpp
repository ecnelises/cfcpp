/* cf-test
purpose = "The deduced inner type must satisfy the placeholder constraint."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "diagnose"
code = "E.constraint.placeholder"
*/
#include <concepts>
int main() {
  int n = 42;
  int *p = &n;
  std::floating_point auto **q = &p; // cf-fail
}
