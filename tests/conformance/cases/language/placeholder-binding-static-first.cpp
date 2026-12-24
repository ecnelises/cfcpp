/* cf-test
purpose = "Allow an automatic binding after a static placeholder."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  static int _ = 0;
  int a[] = {42, 1};
  auto [x, _] = a;
  return x;
}
