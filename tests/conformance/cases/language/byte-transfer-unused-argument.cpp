/* cf-test
purpose = "Pass an uninitialized byte to an unused by-value parameter."
clauses = ["basic.indet", "expr.call"]
mode = "run"
result = 42
*/
int f(unsigned char) { return 42; }
int main() {
  unsigned char x;
  return f(x);
}
