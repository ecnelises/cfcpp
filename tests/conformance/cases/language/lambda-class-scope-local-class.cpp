/* cf-test
purpose = "Initialize an object of a class declared in a function."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  struct X {
    int n = 42;
    int result = [&] { return n; }();
  };
  X x;
  return x.result;
}
