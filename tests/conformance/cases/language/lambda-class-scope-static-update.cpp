/* cf-test
purpose = "Update a block static through a member initializer lambda."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  static int n = 41;
  struct X {
    int x = [&] { return ++n; }();
  };
  return X{}.x;
}
