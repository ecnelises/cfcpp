/* cf-test
purpose = "Convert using a nested alias template."
clauses = ["dcl.ambig.res", "expr.type.conv"]
mode = "run"
result = 42
*/
struct X {
  template<class U> using Data = U;
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<int>::Data<int>(42));
  return y.n;
}
