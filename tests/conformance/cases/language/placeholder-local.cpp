/* cf-test
purpose = "Keep an earlier use of the sole placeholder valid."
clauses = ["basic.scope.scope"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int _ = 40;
  _ += 2;
  int n = _;
  long _ = n;
  return n;
}
