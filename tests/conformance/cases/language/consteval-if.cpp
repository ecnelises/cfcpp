/* cf-test
purpose = "Keep the immediate invocation inside the consteval arm of the statement."
clauses = ["expr.const","stmt.if"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
constexpr int adjust(int n) {
  if consteval {
    return twice(n);
  } else {
    return n + 2;
  }
}
static_assert(adjust(21) == 42);
int main() { return adjust(40); }
