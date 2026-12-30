/* cf-test
purpose = "Read an inherited static data member."
clauses = ["dcl.ambig.res", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct X {
  static constexpr int n = 42;
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<int>::n);
  return y.n;
}
