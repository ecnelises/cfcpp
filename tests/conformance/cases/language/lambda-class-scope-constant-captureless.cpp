/* cf-test
purpose = "Use a constant value in a captureless lambda inside a local class."
clauses = ["expr.prim.lambda.capture", "basic.def.odr"]
mode = "run"
result = 42
*/
int main() {
  constexpr int n = 42;
  struct L {
    int x = [] { return n; }();
  };
  return L{}.x;
}
