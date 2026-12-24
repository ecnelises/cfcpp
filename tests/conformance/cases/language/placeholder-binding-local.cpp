/* cf-test
purpose = "Mix automatic variables and structured bindings."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int a[] = {42, 1};
  int _ = 1;
  auto [x, _] = a;
  int _ = 2;
  return x;
}
