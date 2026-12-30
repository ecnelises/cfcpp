/* cf-test
purpose = "Clean up the switch initializer after case-local objects."
clauses = ["stmt.jump", "stmt.switch"]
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
  switch (D t(2); 1) {
  case 1: {
    D f(4);
    goto L;
  }
  }
L:
  return trace;
}
