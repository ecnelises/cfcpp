/* cf-test
purpose = "Allow annotations at both ends of a declarator list."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int x [[indeterminate]] = 40, y = 2, z [[indeterminate]];
  z = x + y;
  return z;
}
