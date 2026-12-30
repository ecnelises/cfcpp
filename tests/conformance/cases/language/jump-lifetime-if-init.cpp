/* cf-test
purpose = "End the lifetime of the if initializer after its body locals."
clauses = ["stmt.jump", "stmt.if"]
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
  if (D x(4); true) {
    D y(2);
    goto L;
  }
L:
  return trace;
}
