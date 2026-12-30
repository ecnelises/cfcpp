/* cf-test
purpose = "Preserve ordinary qualified function lookup."
clauses = ["dcl.ambig.res", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct X {
  static int value() { return 42; }
};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(X::value());
  return y.n;
}
