/* cf-test
purpose = "Reject a list consisting entirely of untyped braced clauses."
clauses = ["dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.deduction.list"
*/
#include <initializer_list>
int main() {
  auto items = {{1}, {2}}; // cf-fail
  return 42;
}
