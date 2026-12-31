/* cf-test
purpose = "Respect postfix side effects during constant evaluation of a compound assignment."
clauses = ["intro.execution", "expr.ass"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign"]
*/
constexpr int step() {
  unsigned char v = 20;
  v += v++;
  return v + 1;
}
static_assert(step() == 42);
int main() { return step(); }
