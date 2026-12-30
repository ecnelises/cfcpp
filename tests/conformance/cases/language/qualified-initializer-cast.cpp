/* cf-test
purpose = "Use a nonempty member type conversion as the initializer."
clauses = ["dcl.ambig.res", "expr.type.conv"]
mode = "run"
result = 42
*/
struct X {};
template<class T> struct Y : X {
  using Item = T;
};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<int>::Item(42));
  return y.n;
}
