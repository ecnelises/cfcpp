/* cf-test
purpose = "An unconstrained double cannot initialize an integral placeholder"
clauses = ["dcl.spec.auto","dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.constraint.placeholder"
*/
#include <concepts>
int main() {
  std::integral auto x = 2.0; // cf-fail
}
