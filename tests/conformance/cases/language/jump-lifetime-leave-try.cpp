/* cf-test
purpose = "Destroy a try-block local when leaving by goto."
clauses = ["except.handle", "stmt.goto"]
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
  try {
    D d(4);
    goto L;
  } catch (...) {
    return 1;
  }
L: { D e(2); }
  return trace;
}
