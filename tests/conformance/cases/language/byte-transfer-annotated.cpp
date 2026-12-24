/* cf-test
purpose = "Transfer bytes with an explicitly indeterminate initial state."
clauses = ["basic.indet", "dcl.attr.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  [[indeterminate]] unsigned char x;
  unsigned char y = x;
  y = 42;
  return y;
}
