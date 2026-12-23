/* cf-test
purpose = "Reject a reinterpretation only when it is evaluated in a constant expression."
clauses = ["expr.const", "expr.reinterpret.cast"]
mode = "run"
result = 42
*/
constexpr int inspect(bool read) {
  int n = 13;
  if (read)
    return reinterpret_cast<unsigned &>(n);
  return 42;
}
static_assert(inspect(false) == 42);
int main() { return inspect(true) == 13 ? 42 : 1; }
