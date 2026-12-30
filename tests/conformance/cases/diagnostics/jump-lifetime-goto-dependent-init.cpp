/* cf-test
purpose = "Reject bypassing a dependent variable whose class has a default member initializer."
clauses = ["stmt.dcl", "temp.inst"]
mode = "diagnose"
code = "E.jump.init"
*/
template<class T> int f() {
  goto L; // cf-fail
  T obj;
L:
  obj.v = 42;
  return obj.v;
}
struct S {
  int v = 0;
};
int main() { return f<S>(); }
