/* cf-test
purpose = "Apply a leading declaration attribute to the structured binding object."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int a[]{20, 22};
  [[indeterminate]] auto [x, y] = a;
  return x + y;
}
