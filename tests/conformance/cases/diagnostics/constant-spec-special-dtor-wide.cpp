/* cf-test
purpose = "Demanding destruction checks the dependent exception specification."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int N> struct X {
  ~X() noexcept(N) {}
};
int main() {
  X<42> x; // cf-fail
  return noexcept(x.~X()) ? 42 : 1;
}
