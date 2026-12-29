/* cf-test
purpose = "Deduction rejects a narrowing integer after a user-defined conversion."
clauses = ["dcl.fct.spec", "expr.const", "over.match.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
*/
struct Flag {
  constexpr operator int() const { return 2; }
};
template<class T> struct X {
  int a;
  X(int n) : a(n) {}
};
explicit(Flag{}) X(int) -> X<int>;
int main() {
  X x(42); // cf-fail
  return x.a;
}
