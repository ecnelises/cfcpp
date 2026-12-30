/* cf-test
purpose = "Initialize a block static object from a nested template-id."
clauses = ["dcl.ambig.res", "stmt.dcl"]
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
  static B b(Y<Y<int>>::value());
  return b.n;
}
