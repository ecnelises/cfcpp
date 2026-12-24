/* cf-test
purpose = "Allow a selected erroneous byte to be replaced."
clauses = ["basic.indet", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
constexpr int test() {
  unsigned char x, y = 0;
  auto z = true ? x : y;
  z = 42;
  return z;
}
static_assert(test() == 42);
int main() { return 42; }
