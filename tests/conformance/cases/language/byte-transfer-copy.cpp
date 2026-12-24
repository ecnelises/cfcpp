/* cf-test
purpose = "Copy a byte twice before replacing its value."
clauses = ["basic.indet", "dcl.init"]
mode = "run"
result = 42
*/
int main() {
  unsigned char x;
  unsigned char a = x, b = a;
  b = 42;
  return b;
}
