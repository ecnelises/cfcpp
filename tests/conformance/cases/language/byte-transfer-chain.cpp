/* cf-test
purpose = "Pass a byte through a nested assignment and its resulting lvalue."
clauses = ["basic.indet", "conv.lval"]
mode = "run"
result = 42
*/
int main() {
  unsigned char x, y, z;
  z = (y = x);
  z = 42;
  return z;
}
