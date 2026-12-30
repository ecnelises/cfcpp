/* cf-test
purpose = "Convert a function designator to a wide integer with a C-style cast."
clauses = ["expr.cast", "conv.func"]
mode = "run"
result = 42
*/
int f() { return 42; }
int main() {
  auto n = (unsigned long long)f;
  using P = int (*)();
  return P(n)();
}
