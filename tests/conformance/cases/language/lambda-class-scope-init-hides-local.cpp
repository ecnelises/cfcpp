/* cf-test
purpose = "Bind an init-capture that hides an enclosing automatic variable."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  int n = 7;
  struct X {
    int x = [&, n = 42] { return n; }();
  };
  return X{}.x;
}
