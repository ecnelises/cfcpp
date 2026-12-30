/* cf-test
purpose = "Direct initialization of an arithmetic object cannot reinterpret a pointer."
clauses = ["expr.cast", "dcl.init"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  int a;
  int b(&a); // cf-fail
  return 42;
}
