/* cf-test
purpose = "Use the address of an intervening local object."
clauses = ["stmt.switch", "expr.unary.op"]
mode = "run"
result = 42
*/
int test(int n) {
  switch (n) {
  case 0:
    int x;
    break;
  case 1: {
    int *p = &x;
    *p = 42;
    return x;
  }
  }
  return 0;
}
int main() { return test(1); }
