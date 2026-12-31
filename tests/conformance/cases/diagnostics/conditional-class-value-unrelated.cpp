/* cf-test
purpose = "Diagnose unrelated class operands with no common conversion."
clauses = ["expr.cond"]
mode = "diagnose"
code = "E.type.conditional"
*/
struct S {};
struct T {};
int main() {
  auto x = true ? S{} : T{}; // cf-fail
  return 42;
}
