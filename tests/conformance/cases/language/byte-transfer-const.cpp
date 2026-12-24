/* cf-test
purpose = "Initialize a const unsigned char without observing the source bits."
clauses = ["basic.indet", "dcl.init"]
mode = "run"
result = 42
*/
int main() {
  unsigned char x;
  const unsigned char y = x;
  unsigned char z = y;
  z = 42;
  return z;
}
