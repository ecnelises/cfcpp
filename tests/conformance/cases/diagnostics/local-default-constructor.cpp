/* cf-test
purpose = "A constructor argument passed by reference cannot odr-use a local constant."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
struct Ref {
  Ref(const int &);
};
int main() {
  const int x = 42;
  int read(Ref r = Ref(x)); // cf-fail
  return 42;
}
