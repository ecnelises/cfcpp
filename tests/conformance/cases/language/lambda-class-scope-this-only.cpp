/* cf-test
purpose = "Preserve an explicit this capture without a default."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int result = [this] { return n; }();
};
int main() {
  X x;
  return x.result;
}
