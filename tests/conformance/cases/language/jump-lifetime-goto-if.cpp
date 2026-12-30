/* cf-test
purpose = "Enter a branch independently of its condition."
clauses = ["stmt.dcl", "stmt.if"]
mode = "run"
result = 42
*/
void write(int &v) { v = 42; }
int main() {
  goto L;
  if (false) {
    int x;
  L:
    write(x);
    return x;
  }
  return 0;
}
