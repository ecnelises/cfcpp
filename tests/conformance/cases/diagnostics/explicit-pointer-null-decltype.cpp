/* cf-test
purpose = "Check a cast from nullptr inside decltype."
clauses = ["expr.reinterpret.cast", "dcl.type.decltype"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int main() {
  using A = decltype(int(nullptr)); // cf-fail
  return 42;
}
