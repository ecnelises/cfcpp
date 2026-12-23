/* cf-test
purpose = "Call through a local pointer to an immediate function inside the consteval arm."
clauses = ["expr.const","stmt.if"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
constexpr int f(int n) {
  if consteval {
    auto p = twice;
    return p(n);
  }
  return n;
}
static_assert(f(21) == 42);
int main() { return f(42); }
