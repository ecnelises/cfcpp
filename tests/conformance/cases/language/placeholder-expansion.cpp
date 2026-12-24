/* cf-test
purpose = "Hide the expansion variable in each instantiated body."
clauses = ["basic.scope.scope", "stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 40;
  template for (auto _ : {6, 7}) {
    int _ = 1;
    n += _;
  }
  return n;
}
