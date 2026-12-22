/* cf-test
purpose = "A pointer assignment context may discard noexcept when selecting a function"
clauses = ["over.over","conv.fctptr"]
mode = "run"
result = 42
*/
int f(int n) noexcept { return n; }
int f(bool) { return 0; }
int main() {
  int (*p)(int) = nullptr;
  p = &f;
  return p(42);
}
