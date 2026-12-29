/* cf-test
purpose = "Completing a class requires a valid explicit-specifier even without a constructor call."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int I> struct X {
  explicit(I) X(int) {}
};
int main() {
  return sizeof(X<2>) ? 42 : 1; // cf-fail
}
