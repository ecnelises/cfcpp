/* cf-test
purpose = "Read a usable local constant without capturing it."
clauses = ["expr.prim.lambda.capture", "basic.def.odr"]
mode = "run"
result = 42
*/
int main() {
  constexpr int n = 42;
  struct L {
    int x = [&] { return n; }();
  };
  return L{}.x;
}
