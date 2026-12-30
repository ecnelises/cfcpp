/* cf-test
purpose = "End a catch-all handler before executing the target."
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
    throw 0;
  } catch (...) {
    D x(4);
    goto L;
  }
L: { D y(2); }
  return trace;
}
