/* cf-test
purpose = "Hide a for loop initializer in its outermost body."
clauses = ["basic.scope.scope", "basic.scope.block"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 40;
  for (int _ = 0; _ < 2; ++_) {
    int _ = 1;
    n += _;
  }
  return n;
}
