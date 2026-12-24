/* cf-test
purpose = "Read and discard a volatile byte without giving it a numeric use."
clauses = ["basic.indet", "conv.lval"]
mode = "run"
result = 42
*/
int main() {
  volatile unsigned char x;
  x;
  (void)x;
  return 42;
}
