/* cf-test
purpose = "A substituted sum of two narrows to bool."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int N> struct X {
  int f() const noexcept(N + 1); // cf-fail
};
int main() { return noexcept(X<1>{}.f()) ? 42 : 1; }
