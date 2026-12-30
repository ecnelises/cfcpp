/* cf-test
purpose = "End lifetimes in one block before activating the target block."
clauses = ["stmt.jump", "stmt.dcl"]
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
    D x(4);
    goto L;
  }
  {
    int x;
  L:
    x = 2;
    trace = 10 * trace + x;
  }
  return trace;
}
