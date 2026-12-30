/* cf-test
purpose = "Leave a nested handler while keeping the outer handler active."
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
    throw 2;
  } catch (int i) {
    D a(i);
    try {
      throw 4;
    } catch (int j) {
      D b(j);
      goto L;
    }
  L:;
  }
  return trace;
}
