/* cf-test
purpose = "Transfer an erroneous value through assignment before repair."
clauses = ["basic.indet", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
constexpr int test() {
  unsigned char x;
  unsigned char y = 0;
  y = x;
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
