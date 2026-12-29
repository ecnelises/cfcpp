/* cf-test
purpose = "Reject a narrowing explicit-specifier when forming a class constructor."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int I> struct X {
  explicit(I) X(int) {}
};
int main() {
  X<2> x(1); // cf-fail
  return 42;
}
