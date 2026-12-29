/* cf-test
purpose = "Do not force a narrowing member exception specification while completing a class."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<int N> struct X {
  int f() const noexcept(N) { return 42; }
};
int main() {
  X<42> x;
  return sizeof(x) ? 42 : 1;
}
