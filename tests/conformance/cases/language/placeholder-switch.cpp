/* cf-test
purpose = "Hide the switch initializer in its outermost body."
clauses = ["basic.scope.scope", "basic.scope.block"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  switch (int _ = 2) {
  case 2:
    int _ = 42;
    return _;
  }
  return 1;
}
