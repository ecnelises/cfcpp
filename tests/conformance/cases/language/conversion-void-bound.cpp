/* cf-test
purpose = "Use a void expression in a constant array bound."
clauses = ["expr.type.conv", "expr.const"]
mode = "run"
result = 42
*/
int effects;
void touch() { ++effects; }
int main() {
  int a[(void(), 2)] = {21, 21};
  return a[0] + a[1];
  return effects == 0 ? 42 : 1;
}
