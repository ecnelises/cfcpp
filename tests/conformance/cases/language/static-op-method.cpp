/* cf-test
purpose = "Calling a named static member preserves the object expression side effect"
clauses = ["class.static.mfct","expr.ref"]
mode = "run"
result = 42
*/
int n = 0;
struct A {
  static int f(int a) { return a; }
};
A get() {
  ++n;
  return A{};
}
int main() {
  int r = get().f(41);
  return r + n;
}
