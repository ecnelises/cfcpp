/* cf-test
purpose = "Diagnose narrowing in an unevaluated sizeof operand."
clauses = ["expr.cast", "expr.sizeof"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int x;
int main() {
  auto u = sizeof((int)&x); // cf-fail
  return 42;
}
