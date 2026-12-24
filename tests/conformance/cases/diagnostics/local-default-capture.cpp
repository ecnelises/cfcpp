/* cf-test
purpose = "A local address is required when a nested expression captures a local object by reference."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int main() {
  int x = 42;
  int read(int y = [&x] { return x; }()); // cf-fail
  return 42;
}
