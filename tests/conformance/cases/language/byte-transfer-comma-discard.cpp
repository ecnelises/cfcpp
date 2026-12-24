/* cf-test
purpose = "Discard a volatile byte on the left of a comma."
clauses = ["basic.indet", "expr.comma"]
mode = "run"
result = 42
*/
int main() {
  volatile unsigned char x;
  return (x, 42);
}
