/* cf-test
purpose = "Require a type after a typename disambiguator."
clauses = ["dcl.ambig.res", "temp.res"]
mode = "diagnose"
code = "E.lookup.type"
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
  B y(typename Y<int>::value()); // cf-fail
  return y.n;
}
