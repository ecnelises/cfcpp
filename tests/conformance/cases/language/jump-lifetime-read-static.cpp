/* cf-test
purpose = "Allow a jump across a statically initialized local static."
clauses = ["stmt.dcl", "basic.start.static"]
mode = "run"
result = 42
*/
int main() {
  goto L;
  static int k = 42;
L:
  return k;
}
