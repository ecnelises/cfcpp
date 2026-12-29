/* cf-test
purpose = "Do not apply the explicit reference rules to ordinary initialization."
clauses = ["expr.cast", "dcl.init.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  unsigned x = 42;
  int &a = x; // cf-fail
  return a;
}
