/* cf-test
purpose = "Clean up one array before jumping into the scope of another."
clauses = ["stmt.jump", "dcl.array"]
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
  {
    int b[2];
  L:
    b[1] = trace;
    return b[1];
  }
}
