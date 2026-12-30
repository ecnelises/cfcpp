/* cf-test
purpose = "Reject the wrong argument type after parsing a function name as a value."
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
  B y(Y<int>::value); // cf-fail
  return y.n;
}
