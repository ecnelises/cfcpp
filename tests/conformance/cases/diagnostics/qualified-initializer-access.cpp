/* cf-test
purpose = "Enforce private access after identifying an initializer."
clauses = ["dcl.ambig.res", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct X {
private:
  static int value() { return 42; }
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
