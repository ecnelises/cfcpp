/* cf-test
purpose = "Start new lifetimes on repeated entries to the same label."
clauses = ["stmt.dcl", "basic.life"]
mode = "run"
result = 42
*/
int trace;
int main() {
  int n = 0;
again:
  if (n == 2)
    return trace;
  {
    goto L;
    int x;
  L:
    x = n++ ? 2 : 4;
    trace = trace * 10 + x;
  }
  goto again;
}
