/* cf-test
purpose = "Let the lambda declare a variable with the enclosing name."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  struct L {
    int x = [&] {
      int n = 42;
      return n;
    }();
  };
  return L{}.x;
}
