/* cf-test
purpose = "Use the else arm as the immediate context of a negated consteval if."
clauses = ["expr.const","stmt.if"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
constexpr int adjust(int n) {
  if !consteval {
    return n + 2;
  } else {
    return twice(n);
  }
}
static_assert(adjust(21) == 42);
int main() { return adjust(40); }
