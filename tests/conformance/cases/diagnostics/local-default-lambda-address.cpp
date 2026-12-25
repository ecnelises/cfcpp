/* cf-test
purpose = "Reject capturing an enclosing const local to take its address inside a lambda in a default argument."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int main() {
  const int k = 42;
  int f(int y = [&k] { return *&k; }()); // cf-fail
  return 42;
}
