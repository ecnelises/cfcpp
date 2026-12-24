/* cf-test
purpose = "Initialize an annotated lambda parameter."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  return []([[indeterminate]] int x) { return x; }(42);
}
