/* cf-test
purpose = "Reject an unknown qualified name."
clauses = ["dcl.ambig.res", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct X {};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<int>::absent()); // cf-fail
  return 42;
}
