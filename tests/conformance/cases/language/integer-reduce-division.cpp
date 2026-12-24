/* cf-test
purpose = "Fold identical dividend and divisor only on paths with a defined quotient."
clauses = ["intro.execution", "expr.mul", "expr.cond"]
mode = "run"
result = 42
*/
int f(int x) { return x ? 42 * (x / x) + x % x : 42; }
int main() {
  return f(0) == 42 && f(-1) == 42 && f(-2147483647 - 1) == 42 ? 42 : 1;
}
