/* cf-test
purpose = "Use the implicit object through a reference capture default."
clauses = ["expr.prim.lambda.capture", "class.mem"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int result = [&] { return n; }();
};
int main() {
  X x;
  return x.result;
}
