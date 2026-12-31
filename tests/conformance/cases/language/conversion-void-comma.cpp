/* cf-test
purpose = "Evaluate a void left operand without changing the right operand."
clauses = ["expr.type.conv", "expr.comma"]
mode = "run"
result = 42
*/
int main() {
  int n = (void(), 42);
  if (n != 42)
    return 1;
  return 42;
}
