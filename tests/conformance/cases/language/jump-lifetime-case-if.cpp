/* cf-test
purpose = "Dispatch to a case inside a nested if statement."
clauses = ["stmt.switch", "stmt.if"]
mode = "run"
result = 42
*/
int test(int n) {
  switch (n) {
  case 0:
    int x;
    if (n) {
    case 1:
      x = 42;
      return x;
    }
    break;
  }
  return 1;
}
int main() { return test(1); }
