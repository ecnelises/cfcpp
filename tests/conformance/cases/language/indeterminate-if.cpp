/* cf-test
purpose = "Accept a condition declaration with a leading attribute."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  if ([[indeterminate]] int n = 42)
    return n;
  return 1;
}
