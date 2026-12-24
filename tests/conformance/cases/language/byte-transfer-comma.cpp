/* cf-test
purpose = "Propagate only the right operand of the comma operator."
clauses = ["basic.indet", "expr.comma"]
mode = "run"
result = 42
*/
int main() {
  unsigned char x;
  int i = 0;
  unsigned char y = (++i, x);
  y = 41;
  return y + i;
}
