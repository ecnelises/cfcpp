/* cf-test
purpose = "Convert nullptr to a pointer-sized integer in a C-style cast."
clauses = ["expr.reinterpret.cast", "expr.cast"]
mode = "run"
result = 42
*/
using Word = unsigned long long;
int main() {
  auto u = (Word) nullptr;
  return 42;
}
