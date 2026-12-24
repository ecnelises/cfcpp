/* cf-test
purpose = "Attach attributes to individual ignored bindings."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int a[]{1, 42, 2};
  auto [_ [[maybe_unused]], n, _ [[maybe_unused]]] = a;
  return n;
}
