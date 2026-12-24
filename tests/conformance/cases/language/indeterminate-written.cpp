/* cf-test
purpose = "A later write establishes a value in initially indeterminate storage."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  [[indeterminate]] int n;
  n = 42;
  return n;
}
