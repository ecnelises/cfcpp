/* cf-test
purpose = "Hide an ambiguous pair inside a nested block."
clauses = ["basic.scope.scope", "basic.scope.block"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int _ = 0;
  int _ = 1;
  {
    int _ = 42;
    return _;
  }
}
