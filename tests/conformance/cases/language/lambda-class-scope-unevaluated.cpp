/* cf-test
purpose = "Use a local in sizeof without capturing it."
clauses = ["expr.prim.lambda.capture", "expr.sizeof"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  struct X {
    int x = [&] { return sizeof(n) == sizeof(int) ? 42 : 0; }();
  };
  return X{}.x;
}
