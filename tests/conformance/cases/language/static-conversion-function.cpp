/* cf-test
purpose = "A cast may drop noexcept after resolving a function and decaying its designator."
clauses = ["expr.static.cast", "conv.fctptr", "conv.func"]
mode = "run"
result = 42
*/
int f(int n) noexcept { return n; }
int main() {
  auto p = static_cast<int (*)(int)>(f);
  return p(42);
}
