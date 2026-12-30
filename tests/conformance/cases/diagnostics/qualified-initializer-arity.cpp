/* cf-test
purpose = "Reject an extra argument to a qualified function."
clauses = ["dcl.ambig.res", "over.match"]
mode = "diagnose"
code = "E.overload.none"
*/
struct X {
  static int value() { return 42; }
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<int>::value(1)); // cf-fail
  return y.n;
}
