/* cf-test
purpose = "Deduce the non-throwing status along with the function type."
clauses = ["temp.deduct.type", "except.spec"]
mode = "run"
result = 42
*/
int f(int x) noexcept { return x + 1; }
int f(char) { return 0; }
template<class T, bool N> int g(T (*p)(T) noexcept(N)) {
  static_assert(N);
  return p(41);
}
int main() { return g(f); }
