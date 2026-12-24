/* cf-test
purpose = "Allow an automatic placeholder after a local extern declaration."
clauses = ["basic.scope.scope"]
mode = "run"
result = 42
years = [26]
*/
int _ = 42;
int main() {
  extern int _;
  int n = _;
  int _ = 0;
  return n;
}
