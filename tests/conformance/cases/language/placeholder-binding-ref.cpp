/* cf-test
purpose = "Keep a distinct reference for each retained binding."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int a[]{1, 40, 2};
  auto &[_, n, _] = a;
  n += 2;
  return a[1];
}
