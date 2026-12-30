/* cf-test
purpose = "Use a braced type conversion inside a direct initializer."
clauses = ["dcl.ambig.res", "expr.type.conv"]
mode = "run"
result = 42
*/
struct X {
  using Type = int;
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<int>::Type{42});
  return y.n;
}
