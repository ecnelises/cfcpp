/* cf-test
purpose = "Enter a switch body from outside its dispatch."
clauses = ["stmt.dcl", "stmt.switch"]
mode = "run"
result = 42
*/
void write(int &v) { v = 42; }
int main() {
  goto L;
  switch (0) {
  case 0:
    int x;
  L:
    write(x);
    return x;
  }
  return 0;
}
