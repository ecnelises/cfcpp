/* cf-test
purpose = "An automatic reference to an automatic object is not usable in constant expressions here."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int main() {
  int k = 42;
  int &x = k;
  int read(int y = x); // cf-fail
  return 42;
}
