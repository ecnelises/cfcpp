/* cf-test
purpose = "Skip a parenthesized shift inside a non-type argument."
clauses = ["dcl.ambig.res", "temp.names"]
mode = "run"
result = 42
*/
struct X {
  static int value() { return 42; }
};
template<int N> struct Z : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Z<(8 >> 1)>::value());
  return y.n;
}
