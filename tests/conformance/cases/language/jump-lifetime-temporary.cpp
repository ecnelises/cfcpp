/* cf-test
purpose = "End a reference-extended temporary after a later local."
clauses = ["stmt.jump", "class.temporary"]
mode = "run"
result = 24
*/
int trace;
struct D {
  int n;
  D(int i) : n(i) {}
  ~D() { trace = trace * 10 + n; }
};
int main() {
  {
    const D &d = D(4);
    D t(2);
    goto L;
  }
L:
  return trace;
}
