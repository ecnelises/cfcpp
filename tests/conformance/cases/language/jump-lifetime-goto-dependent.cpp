/* cf-test
purpose = "Check the trivial default constructor of a substituted type."
clauses = ["stmt.dcl", "temp.inst"]
mode = "run"
result = 42
*/
struct B {
  int v;
};
template<class T> int f() {
  goto L;
  T obj;
L:
  obj.v = 42;
  return obj.v;
}
int main() { return f<B>(); }
