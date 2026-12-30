/* cf-test
purpose = "Use a later call to disambiguate an earlier empty functional conversion."
clauses = ["dcl.ambig.res", "expr.type.conv"]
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
  B(int a, int b) : n(a + b) {}
};
int main() {
  B y(int(), Y<int>::value());
  return y.n;
}
