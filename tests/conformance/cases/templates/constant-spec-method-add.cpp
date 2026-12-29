/* cf-test
purpose = "A substituted sum of one is representable."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<int N> struct X {
  int f() const noexcept(N + 1) { return 42; }
};
int main() { return noexcept(X<0>{}.f()) ? 42 : 1; }
