/* cf-test
purpose = "Read the previously initialized member of each constructed object."
clauses = ["class.base.init", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n;
  int result = [&] { return n; }();
  X(int x) : n(x) {}
};
int main() {
  X a(20), b(22);
  return a.result + b.result;
}
