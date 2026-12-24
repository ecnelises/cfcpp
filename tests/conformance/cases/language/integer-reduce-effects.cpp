/* cf-test
purpose = "Retain side effects of calls feeding absorbed arithmetic."
clauses = ["intro.execution", "expr.call", "expr.mul", "expr.bit.and"]
mode = "run"
result = 42
*/
int n;
int next() {
  ++n;
  return n;
}
int main() {
  int a = next() * 0;
  int b = 0 * next();
  int c = next() & 0;
  return n == 3 && (a | b | c) == 0 ? 42 : 1;
}
