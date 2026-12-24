/* cf-test
purpose = "Shadow the parameter with a single local placeholder."
clauses = ["basic.scope.scope", "basic.scope.block"]
mode = "run"
result = 42
years = [26]
*/
int f(int _) {
  int _ = 42;
  return _;
}
int main() { return f(1); }
