/* cf-test
purpose = "The object expression is sequenced before the static member argument"
clauses = ["expr.ref","expr.call"]
mode = "run"
result = 42
*/
int n = 0;
struct S {
  static int read(int i) { return i; }
};
S make() {
  n = 42;
  return {};
}
int main() { return make().read(n); }
