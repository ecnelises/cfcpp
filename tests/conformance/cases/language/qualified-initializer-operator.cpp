/* cf-test
purpose = "Retain the following arithmetic expression."
clauses = ["dcl.ambig.res"]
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
  B y(Y<int>::n + 0);
  return y.n;
}
