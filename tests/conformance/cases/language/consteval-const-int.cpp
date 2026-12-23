/* cf-test
purpose = "Read a usable block-scope constant integral initializer."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
int main() {
  const int x = 21;
  return twice(x);
}
