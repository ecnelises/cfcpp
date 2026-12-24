/* cf-test
purpose = "The constant-expression exception excludes objects with mutable subobjects."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
struct A {
  int n;
  mutable int m;
};
int main() {
  constexpr A x{42, 0};
  int read(int y = x.n); // cf-fail
  return 42;
}
