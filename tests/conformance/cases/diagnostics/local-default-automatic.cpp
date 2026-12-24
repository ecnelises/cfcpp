/* cf-test
purpose = "Diagnose a read from an automatic object even when the caller supplies the argument."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int main() {
  int x = 42;
  int read(int y = x); // cf-fail
  return 42;
}
