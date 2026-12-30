/* cf-test
purpose = "Initialize a namespace-scope object from a qualified call."
clauses = ["dcl.ambig.res", "basic.start.dynamic"]
mode = "run"
result = 42
*/
struct X {
  static int value() { return 42; }
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
B b(Y<int>::value());
int main() { return b.n; }
