/* cf-test
purpose = "A constructor rejects a substituted exception condition that narrows."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int N> struct X {
  X() noexcept(N) {}
};
int main() {
  X<42> x; // cf-fail
  return noexcept(X<42>{}) ? 42 : 1;
}
