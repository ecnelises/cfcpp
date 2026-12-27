/* cf-test
purpose = "An explicit specialization of an explicit object function template accepts a matching ordinary function pointer."
clauses = ["temp.expl.spec", "dcl.fct", "temp.deduct.decl", "expr.unary.op"]
mode = "run"
result = 42
years = [23, 26]
*/
struct S {
  int n;
  template<class T> int f(this T const &, int) { return 1; }
};
template<> int S::f<S>(this const S &self, int n) {
  return self.n + n;
}
int main() {
  int (*p)(const S &, int) = &S::f<S>;
  return p({40}, 2);
}
