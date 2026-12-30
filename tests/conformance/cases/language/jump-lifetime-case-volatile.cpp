/* cf-test
purpose = "Write and read an intervening volatile scalar."
clauses = ["stmt.switch"]
mode = "run"
result = 42
*/
int test(int n) {
  switch (n) {
  case 0:
    volatile int x;
    break;
  case 1: {
    x = 42;
    return x;
  }
  }
  return 0;
}
int main() { return test(1); }
