/* cf-test
purpose = "Hide a while condition in its outermost body."
clauses = ["basic.scope.scope", "basic.scope.block"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  while (int _ = 1) {
    int _ = 42;
    return _;
  }
  return 1;
}
