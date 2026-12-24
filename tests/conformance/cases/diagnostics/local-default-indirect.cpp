/* cf-test
purpose = "Check reference binding for indirect calls in a default argument."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int (*p)(const int &);
int main() {
  const int x = 42;
  int read(int y = (*p)(x)); // cf-fail
  return 42;
}
