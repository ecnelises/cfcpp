/* cf-test
purpose = "Allow a capture default even when the closure needs no state."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n = [&] { return 42; }();
};
int main() { return X{}.n; }
