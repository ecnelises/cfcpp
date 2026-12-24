/* cf-test
purpose = "An ordinary const floating object is not usable as a constant expression."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int main() {
  const double x = 42;
  int read(double y = x); // cf-fail
  return 42;
}
