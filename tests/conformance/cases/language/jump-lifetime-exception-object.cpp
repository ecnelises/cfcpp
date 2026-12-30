/* cf-test
purpose = "Destroy the exception object after a handler-local object."
clauses = ["except.handle", "except.throw"]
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
    throw D(2);
  } catch (const D &) {
    D x(4);
    goto L;
  }
L:
  return trace;
}
