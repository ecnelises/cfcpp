/* cf-test
purpose = "Keep a common unsigned literal intact while reducing its other uses."
clauses = ["intro.execution", "expr.mul", "expr.add"]
mode = "run"
result = 42
*/
unsigned test(unsigned a, unsigned b, unsigned c) {
  unsigned n = 8;
  return n + a * n + b / n + c % n;
}
int main() { return test(3, 65, 18); }
