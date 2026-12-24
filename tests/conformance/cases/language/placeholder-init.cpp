/* cf-test
purpose = "Evaluate every initializer in declaration order."
clauses = ["basic.scope.scope"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 40;
  int _ = ++n, _ = ++n;
  return n;
}
