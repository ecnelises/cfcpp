/* cf-test
purpose = "Propagate an implicit capture of this through nested lambdas."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int result = [&] { return [&] { return n; }(); }();
};
int main() {
  X x;
  return x.result;
}
