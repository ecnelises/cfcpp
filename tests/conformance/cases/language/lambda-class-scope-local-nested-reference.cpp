/* cf-test
purpose = "Capture a variable declared in a lambda body inside a local class member initializer."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  int n = 0;
  struct X {
    int x = [&](int i) {
      int n = i;
      return [&] { return ++n; }();
    }(41);
  };
  return X{}.x;
}
