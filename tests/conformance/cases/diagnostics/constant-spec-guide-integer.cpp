/* cf-test
purpose = "Deduction cannot use an explicit guide with an out-of-range constant."
clauses = ["dcl.fct.spec", "expr.const", "over.match.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
*/
template<class T> struct X {
  int a;
  X(int n) : a(n) {}
};
explicit(42) X(int) -> X<int>;
int main() {
  X x(42); // cf-fail
  return x.a;
}
