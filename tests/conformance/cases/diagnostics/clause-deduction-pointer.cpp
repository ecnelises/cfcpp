/* cf-test
purpose = "The invented initializer list cannot match a pointer placeholder."
clauses = ["dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.deduction.list"
*/
#include <initializer_list>
int main() {
  int n = 0;
  auto *list = {&n, {}}; // cf-fail
  return 42;
}
