/* cf-test
purpose = "An overload set without another source cannot determine the element type."
clauses = ["dcl.type.auto.deduct", "over.over"]
mode = "diagnose"
code = "E.deduction.list"
*/
#include <initializer_list>
int f(int);
int f(int, int);
int main() {
  auto items = {f, f}; // cf-fail
  return 42;
}
