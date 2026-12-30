/* cf-test
purpose = "Evaluate a pointer operand with a side effect exactly once."
clauses = ["expr.cast", "expr.reinterpret.cast"]
mode = "run"
result = 42
*/
int n;
int *p() {
  ++n;
  return nullptr;
}
int main() {
  auto q = (unsigned long long)p();
  return n + 41;
}
