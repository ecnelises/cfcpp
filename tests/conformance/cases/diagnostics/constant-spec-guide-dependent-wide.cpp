/* cf-test
purpose = "A type whose size exceeds one cannot supply a narrowing deduction guide condition."
clauses = ["dcl.fct.spec", "expr.const", "over.match.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
*/
template<class T> struct X {
  int i;
};
template<class T> explicit(sizeof(T)) X(T) -> X<int>;
int main() {
  X x{42}; // cf-fail
  return x.i;
}
