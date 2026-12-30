/* cf-test
purpose = "Activate all intervening declarators in one statement."
clauses = ["stmt.switch", "stmt.dcl"]
mode = "run"
result = 42
*/
int test(int n) {
  switch (n) {
  case 0:
    int x, y;
    break;
  case 1: {
    x = 40;
    y = 2;
    return x + y;
  }
  }
  return 0;
}
int main() { return test(1); }
