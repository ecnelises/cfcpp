/* cf-test
purpose = "Use ordinary conversion to bool for a pointer despite the smaller size of bool."
clauses = ["expr.cast", "conv.bool"]
mode = "run"
result = 42
*/
int main() {
  int i = 42;
  bool b = (bool)&i;
  return b ? 42 : 1;
}
