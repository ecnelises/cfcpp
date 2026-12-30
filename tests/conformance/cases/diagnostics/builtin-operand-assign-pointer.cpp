/* cf-test
purpose = "The result of unary plus cannot be assigned to."
clauses = ["over.built", "expr.unary.op"]
mode = "diagnose"
code = "E.type.modify"
*/
int main() {
  int *p = nullptr;
  +p = nullptr; // cf-fail
  return 42;
}
