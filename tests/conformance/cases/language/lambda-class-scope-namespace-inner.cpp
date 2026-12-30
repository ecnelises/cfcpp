/* cf-test
purpose = "A nested lambda can capture a variable from the outer lambda body."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int f = [] {
  int i = 42;
  return [&] { return i; }();
}();
int main() { return f; }
