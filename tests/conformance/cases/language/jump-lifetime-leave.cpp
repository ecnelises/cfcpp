/* cf-test
purpose = "Destroy the object before executing the target statement."
clauses = ["stmt.jump", "class.dtor"]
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
  {
    D x(4);
    goto L;
  }
L: { D y(2); }
  return trace;
}
