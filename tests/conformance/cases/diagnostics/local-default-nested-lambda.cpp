/* cf-test
purpose = "Reject odr-using an enclosing automatic variable from a nested lambda inside a default argument."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int main() {
  int x = 42;
  int f(int y = [x] { return [x] { return x; }(); }()); // cf-fail
  return 42;
}
