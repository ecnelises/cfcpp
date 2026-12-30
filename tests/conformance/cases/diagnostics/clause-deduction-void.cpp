/* cf-test
purpose = "A void expression cannot supply an initializer list element."
clauses = ["dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.deduction.list"
*/
#include <initializer_list>
void f() {}
int main() {
  auto items = {2, f()}; // cf-fail
  return 42;
}
