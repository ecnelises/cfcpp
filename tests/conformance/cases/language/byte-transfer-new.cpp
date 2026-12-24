/* cf-test
purpose = "Transfer a dynamically allocated indeterminate byte into automatic storage."
clauses = ["basic.indet", "expr.new"]
mode = "run"
result = 42
hosted = true
*/
int main() {
  unsigned char *p = new unsigned char;
  unsigned char x = *p;
  delete p;
  x = 42;
  return x;
}
