/* cf-test
purpose = "Combine a copy default with an explicit this capture."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int result = [=, this] { return n; }();
};
int main() {
  X x;
  return x.result;
}
