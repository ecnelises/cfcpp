/* cf-test
purpose = "Conflicting element deductions cannot form a braced range."
clauses = ["dcl.spec.auto", "stmt.ranged"]
mode = "diagnose"
code = "E.deduction.list"
*/
#include <initializer_list>
void f() {
  for (double x : {1, 2.0}) {} // cf-fail
}
