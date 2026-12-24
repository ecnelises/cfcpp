/* cf-test
purpose = "Initialize a byte result object through a function return."
clauses = ["basic.indet", "stmt.return"]
mode = "run"
result = 42
*/
unsigned char f() {
  unsigned char x;
  return x;
}
int main() {
  unsigned char y = f();
  y = 42;
  return y;
}
