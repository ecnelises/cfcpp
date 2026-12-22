/* cf-test
purpose = "The deduced function return type must meet its placeholder constraint"
clauses = ["dcl.spec.auto","dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.constraint.placeholder"
*/
#include <concepts>
std::integral auto f() {
  return 2.0; // cf-fail
}
