/* cf-test
purpose = "Require an object when the function is non-static."
clauses = ["dcl.ambig.res", "over.match.funcs"]
mode = "diagnose"
code = "E.overload.none"
*/
struct X {
  int value() { return 42; }
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<int>::value()); // cf-fail
  return y.n;
}
