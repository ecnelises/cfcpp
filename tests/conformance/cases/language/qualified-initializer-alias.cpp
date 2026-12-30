/* cf-test
purpose = "Find the function through an intermediate member alias."
clauses = ["dcl.ambig.res", "dcl.typedef"]
mode = "run"
result = 42
*/
struct X {
  static int value() { return 42; }
};
template<class T> struct Y : X {
  using Same = X;
};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<short>::Same::value());
  return y.n;
}
