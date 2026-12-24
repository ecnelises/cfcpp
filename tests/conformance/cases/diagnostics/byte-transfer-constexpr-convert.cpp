/* cf-test
purpose = "Reject a numerical observation of an erroneous value."
clauses = ["basic.indet", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
constexpr int test() {
  unsigned char x;
  auto y = x;
  return int(y); // cf-fail
}
static_assert(test() == 42);
int main() { return 42; }
