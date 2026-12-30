/* cf-test
purpose = "Retain a scalar in a common enclosing block."
clauses = ["stmt.jump", "basic.life"]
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
  int x = 39;
  {
    D a(3);
    goto L;
  }
L:
  return trace + x;
}
