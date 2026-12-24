/* cf-test
purpose = "Shadow an if condition with a single placeholder."
clauses = ["basic.scope.scope", "basic.scope.block"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  if (int _ = 1) {
    int _ = 42;
    return _;
  }
  return 1;
}
