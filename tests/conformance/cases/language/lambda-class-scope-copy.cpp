/* cf-test
purpose = "Access a member through an implicit capture of this with a copy default."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int result = [=] { return n; }();
};
int main() {
  X x;
  return x.result;
}
