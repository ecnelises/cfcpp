/* cf-test
purpose = "Binding a const reference still requires the identity of a local constant."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int main() {
  constexpr int x = 42;
  int read(const int &y = x); // cf-fail
  return 42;
}
