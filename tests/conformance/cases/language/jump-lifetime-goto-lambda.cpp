/* cf-test
purpose = "Use the label and object scopes of the lambda call operator."
clauses = ["stmt.dcl", "expr.prim.lambda"]
mode = "run"
result = 42
*/
void write(int &v) { v = 42; }
int main() {
  return [] {
    goto L;
    int i;
  L:
    write(i);
    return i;
  }();
}
