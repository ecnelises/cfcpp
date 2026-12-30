/* cf-test
purpose = "Reject conversion of a pointer to a narrow integer."
clauses = ["expr.cast", "expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int x;
int main() {
  auto u = (short)&x; // cf-fail
  return 42;
}
