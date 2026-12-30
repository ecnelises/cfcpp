/* cf-test
purpose = "Prefer the current object's member over an enclosing variable."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  int n = 0;
  struct L {
    int n = 42;
    int x = [&] { return n; }();
  };
  return L{}.x;
}
