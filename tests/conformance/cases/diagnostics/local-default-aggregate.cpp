/* cf-test
purpose = "An aggregate can bind an automatic object through a reference member."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
struct Ref {
  const int &n;
};
int main() {
  const int x = 42;
  int read(Ref r = {x}); // cf-fail
  return 42;
}
