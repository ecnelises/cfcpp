/* cf-test
purpose = "Keep the common enclosing object alive at the target."
clauses = ["stmt.jump", "basic.life"]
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
  D x(3);
  {
    D y(4);
    {
      D z(2);
      goto L;
    }
  }
L:
  return trace;
}
