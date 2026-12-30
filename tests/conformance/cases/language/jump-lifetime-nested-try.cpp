/* cf-test
purpose = "Leave an inner try block without ending the outer scope."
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
    try {
      D b(4);
      goto L;
    } catch (...) {
      return 0;
    }
  L:;
  } catch (...) {
    return 1;
  }
  return trace;
}
