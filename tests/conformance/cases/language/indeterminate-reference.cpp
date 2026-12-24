/* cf-test
purpose = "Binding a reference does not alter its referent."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int x = 42;
  int &y [[indeterminate]] = x;
  return y;
}
