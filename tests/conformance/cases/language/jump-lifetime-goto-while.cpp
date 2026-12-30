/* cf-test
purpose = "Enter a loop body independently of the loop test."
clauses = ["stmt.dcl", "stmt.while"]
mode = "run"
result = 42
*/
void write(int &v) { v = 42; }
int main() {
  goto L;
  while (false) {
    int x;
  L:
    write(x);
    return x;
  }
  return 0;
}
