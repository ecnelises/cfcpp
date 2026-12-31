/* cf-test
purpose = "Use a decltype specifier followed by empty parentheses."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  return (decltype(x)()) == 0 ? 42 : 0;
}
