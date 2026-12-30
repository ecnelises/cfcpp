/* cf-test
purpose = "Diagnose narrowing after deduction succeeds."
clauses = ["dcl.type.auto.deduct", "dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
#include <initializer_list>
int main() {
  auto items = {1, {2.5}}; // cf-fail
  return 42;
}
