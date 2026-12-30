/* cf-test
purpose = "Reject bypassing an array of explicitly constructed objects."
clauses = ["stmt.dcl", "dcl.array"]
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
  D d[2] = {D(2), D(4)};
L:
  return trace;
}
