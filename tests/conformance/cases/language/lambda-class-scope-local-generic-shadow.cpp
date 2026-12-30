/* cf-test
purpose = "Preserve a generic lambda's own local declarations."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  int n = 3;
  struct X {
    int x = [&](auto i) {
      auto n = i;
      return n;
    }(42);
  };
  return X{}.x;
}
