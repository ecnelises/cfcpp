/* cf-test
purpose = "Apply the same rule in a function template specialization."
clauses = ["dcl.ambig.res", "temp.inst"]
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
template<class T> int f() {
  B b(Y<T>::value());
  return b.n;
}
int main() { return f<short>(); }
