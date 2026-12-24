/* cf-test
purpose = "Check all potential results of a reference-valued conditional, including a comma expression."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int n;
int main() {
  constexpr int x = 42;
  int read(const int &y = (false ? (0, x) : n)); // cf-fail
  return 42;
}
