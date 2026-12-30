/* cf-test
purpose = "Destroy array elements in reverse order before the target."
clauses = ["stmt.jump", "class.dtor"]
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
  {
    D a[2] = {D(2), D(4)};
    goto L;
  }
L:
  return trace;
}
