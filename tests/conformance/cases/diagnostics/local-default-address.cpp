/* cf-test
purpose = "Taking the address odr-uses an automatic constant."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int main() {
  constexpr int x = 42;
  int read(const int *p = &x); // cf-fail
  return 42;
}
