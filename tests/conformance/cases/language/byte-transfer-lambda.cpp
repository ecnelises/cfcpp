/* cf-test
purpose = "Forward an unsigned char through a lambda parameter and result."
clauses = ["basic.indet", "expr.call"]
mode = "run"
result = 42
*/
int main() {
  unsigned char x;
  auto f = [](unsigned char b) { return b; };
  auto n = f(x);
  n = 42;
  return n;
}
