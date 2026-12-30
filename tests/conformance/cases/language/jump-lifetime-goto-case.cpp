/* cf-test
purpose = "Retain an existing object across a goto within a switch."
clauses = ["stmt.switch", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  int key = 1;
  switch (key) {
  case 0:
    int a;
    break;
  case 1:
    a = 40;
    goto L;
  default:
  L:
    a += 2;
    return a;
  }
  return 1;
}
