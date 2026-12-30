/* cf-test
purpose = "Do not destroy a local on a jump within its active scope."
clauses = ["stmt.jump", "stmt.goto"]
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
  int n = 0;
  while (n < 2) {
    D a(n++ ? 2 : 4);
    goto next;
  next:;
  }
  return trace;
}
