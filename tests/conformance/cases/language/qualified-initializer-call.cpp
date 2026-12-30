/* cf-test
purpose = "Call an inherited static member in a direct initializer."
clauses = ["dcl.ambig.res", "basic.lookup.qual"]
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
  B y(Y<int>::value());
  return y.n;
}
