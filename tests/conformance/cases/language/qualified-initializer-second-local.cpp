/* cf-test
purpose = "Interpret a parenthesized name as a conversion when the later argument is a call."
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
  int a = 42;
  B y(int(a), Y<int>::value());
  return y.n - 42;
}
