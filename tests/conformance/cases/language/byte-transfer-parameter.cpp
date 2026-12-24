/* cf-test
purpose = "Initialize and overwrite an unsigned char parameter."
clauses = ["basic.indet", "expr.call"]
mode = "run"
result = 42
*/
int f(unsigned char x) {
  x = 42;
  return x;
}
int main() {
  unsigned char x;
  return f(x);
}
