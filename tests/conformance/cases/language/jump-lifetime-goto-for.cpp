/* cf-test
purpose = "Enter the scope of two uninitialized loop variables."
clauses = ["stmt.dcl", "stmt.for"]
mode = "run"
result = 42
*/
int main() {
  goto lab;
  for (int x, y;;) {
  lab:
    x = 40;
    y = 2;
    return x + y;
  }
}
