/* cf-test
purpose = "Parse nested closing angles before the static member."
clauses = ["dcl.ambig.res", "temp.names"]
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
  B y(Y<Y<int>>::value());
  return y.n;
}
