/* cf-test
purpose = "Propagate an explicit inner this capture across a default capture."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int result = [&] { return [this] { return n; }(); }();
};
int main() {
  X x;
  return x.result;
}
