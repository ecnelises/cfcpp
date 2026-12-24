/* cf-test
purpose = "Allow an automatic placeholder after a static declaration."
clauses = ["basic.scope.scope"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  static int _ = 39;
  int n = _ + 3;
  int _ = n;
  return n;
}
