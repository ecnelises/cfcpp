/* cf-test
purpose = "Check the integer width for nullptr."
clauses = ["expr.reinterpret.cast", "expr.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int main() {
  auto u = (short)nullptr; // cf-fail
  return 42;
}
