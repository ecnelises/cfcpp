/* cf-test
purpose = "The address of a constant subobject names its enclosing automatic object."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
struct A {
  int n;
};
int main() {
  constexpr A x{42};
  int read(const int *p = &x.n); // cf-fail
  return 42;
}
