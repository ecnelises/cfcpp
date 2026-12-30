/* cf-test
purpose = "End both unbraced substatement variables before the next statement."
clauses = ["stmt.jump", "stmt.if"]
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
  if (true)
    D a(2), b(4);
  return trace;
}
