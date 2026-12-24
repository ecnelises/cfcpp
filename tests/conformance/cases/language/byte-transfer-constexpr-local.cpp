/* cf-test
purpose = "Carry an erroneous value between automatic variables."
clauses = ["basic.indet", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
constexpr int test() {
  unsigned char x;
  unsigned char y = x;
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
