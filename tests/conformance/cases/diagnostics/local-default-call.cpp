/* cf-test
purpose = "A const reference parameter of a nested call requires the identity of a local object."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int take(const int &);
int main() {
  const int x = 42;
  int read(int y = take(x)); // cf-fail
  return 42;
}
