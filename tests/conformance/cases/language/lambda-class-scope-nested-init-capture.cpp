/* cf-test
purpose = "Start a nested lambda in the initializer of an init-capture."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int x = [x = [&] { return n; }()] { return x; }();
};
int main() { return X{}.x; }
