/* cf-test
purpose = "Select a byte glvalue without observing its value."
clauses = ["basic.indet", "expr.cond"]
mode = "run"
result = 42
*/
int f(bool cond) {
  unsigned char x, y;
  unsigned char z = cond ? x : y;
  z = 42;
  return z;
}
int main() { return f(true) == 42 ? f(false) : 1; }
