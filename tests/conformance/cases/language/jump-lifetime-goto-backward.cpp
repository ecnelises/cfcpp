/* cf-test
purpose = "Enter an earlier nested block through a backward jump."
clauses = ["stmt.dcl", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  int n = 1;
  goto start;
  {
    int x;
  L:
    x = 42;
    return x;
  }
start:
  goto L;
}
