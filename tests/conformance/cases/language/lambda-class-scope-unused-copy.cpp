/* cf-test
purpose = "Use a copy default without an implicit capture."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n = [=] { return 42; }();
};
int main() { return X{}.n; }
