/* cf-test
purpose = "End the lifetime of a for initializer on transfer to an outside label."
clauses = ["stmt.jump", "stmt.for"]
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
  for (D x(4);;) {
    D y(2);
    goto L;
  }
L:
  return trace;
}
