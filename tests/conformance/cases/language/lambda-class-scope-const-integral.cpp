/* cf-test
purpose = "Use a local const integral with a constant initializer."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  const int n = 42;
  struct X {
    int x = [=] { return n; }();
  };
  return X{}.x;
}
