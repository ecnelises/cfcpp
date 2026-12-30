/* cf-test
purpose = "Allow an ordinary block exit within the same try block."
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
    D a(2);
    {
      D b(4);
      goto L;
    }
  L:;
  } catch (...) {
    return 1;
  }
  return trace;
}
