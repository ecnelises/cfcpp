/* cf-test
purpose = "Reject a non-representable integer parameter when the member is used."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int N> struct X {
  int f() const noexcept(N) { return 42; }
};
int main() {
  return noexcept(X<42>{}.f()) ? 42 : 1; // cf-fail
}
