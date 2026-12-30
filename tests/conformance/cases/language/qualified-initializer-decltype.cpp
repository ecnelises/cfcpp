/* cf-test
purpose = "Resolve a static function in a decltype qualifier."
clauses = ["dcl.ambig.res", "dcl.type.decltype"]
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
int main() {
  B y(decltype(Y<int>{})::value());
  return y.n;
}
