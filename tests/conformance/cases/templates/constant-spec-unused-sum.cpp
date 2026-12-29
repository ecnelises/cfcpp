/* cf-test
purpose = "An invalid substituted sum in an unused exception specification is not evaluated."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<int N> struct X {
  int f() const noexcept(N + 1) { return 42; }
};
int main() {
  X<1> x;
  return sizeof(x) ? 42 : 1;
}
