/* cf-test
purpose = "End both unbraced substatement variables before the next condition."
clauses = ["stmt.jump", "stmt.while"]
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
  int i = 1;
  while (i--)
    D a(2), b(4);
  return trace;
}
