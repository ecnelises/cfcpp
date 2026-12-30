/* cf-test
purpose = "Do not activate a skipped dynamically initialized static."
clauses = ["stmt.dcl", "basic.stc.static"]
mode = "run"
result = 42
*/
int trace;
struct D {
  int n;
  D(int i) : n(i) {}
  ~D() { trace = trace * 10 + n; }
};
int main() {
  goto L;
  static D d(1);
L:
  return trace + 42;
}
