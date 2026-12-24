/* cf-test
purpose = "Keep reduction literals in the branches defining them."
clauses = ["intro.execution", "expr.mul", "stmt.if"]
mode = "run"
result = 42
*/
unsigned f(unsigned n, int branch) {
  if (branch == 0)
    return n * 8u;
  if (branch == 1)
    return n / 8u;
  return n % 8u;
}
int main() { return f(9, 0) == 72 && f(91, 1) == 11 && f(63, 2) == 7 ? 42 : 1; }
