/* cf-test
purpose = "Carry an erroneous value through a parameter and return."
clauses = ["basic.indet", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
constexpr unsigned char pass(unsigned char x) { return x; }
constexpr int test() {
  unsigned char x;
  unsigned char y = pass(x);
  y = 42;
  return y;
}
static_assert(test() == 42);
int main() { return 42; }
