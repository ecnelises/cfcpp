/* cf-test
purpose = "Reject bypassing a direct-initialized class object."
clauses = ["stmt.dcl", "class.ctor"]
mode = "diagnose"
code = "E.jump.init"
*/
int trace;
struct D {
  int n;
  D(int i) : n(i) {}
  ~D() { trace = trace * 10 + n; }
};
int main() {
  goto L; // cf-fail
  D d(0);
L:
  return 42;
}
