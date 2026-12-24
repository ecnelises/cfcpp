/* cf-test
purpose = "A discarded volatile name is still read."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int main() {
  volatile int x = 1;
  int read(int y = (x, 42)); // cf-fail
  return 42;
}
