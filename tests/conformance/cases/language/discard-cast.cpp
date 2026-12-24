/* cf-test
purpose = "Discard a non-volatile glvalue in each form of explicit conversion to void."
clauses = ["expr.context", "expr.static.cast", "expr.cast"]
mode = "run"
result = 42
*/
constexpr int run() {
  int x;
  static_cast<void>(x);
  (void)x;
  (void(x));
  return 42;
}
static_assert(run() == 42);
int main() { return run(); }
