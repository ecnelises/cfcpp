/* cf-test
purpose = "Accept an attribute in a switch condition."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  switch ([[indeterminate]] int n = 42) {
  case 42:
    return n;
  }
  return 1;
}
