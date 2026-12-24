/* cf-test
purpose = "Copy uninitialized volatile bytes through storage."
clauses = ["basic.indet", "conv.lval"]
mode = "run"
result = 42
*/
int main() {
  volatile unsigned char x, y;
  y = x;
  unsigned char z = y;
  z = 42;
  return z;
}
