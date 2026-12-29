/* cf-test
purpose = "Reject a narrowing explicit-specifier when forming a class conversion operator."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int I> struct X {
  explicit(I) operator int() const { return 42; }
};
int main() {
  return int(X<2>{}); // cf-fail
}
