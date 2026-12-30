/* cf-test
purpose = "Deduce just the exception specification of a potentially throwing callback."
clauses = ["temp.deduct.type", "except.spec"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
int f(char n) { return 0; }
template<bool N> int g(int (*p)(int) noexcept(N)) {
  static_assert(!N);
  return p(41);
}
int main() { return g(f); }
