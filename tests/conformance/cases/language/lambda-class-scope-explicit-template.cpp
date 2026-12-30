/* cf-test
purpose = "Read the enclosing object in a lambda with an explicit template parameter list."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n = 40;
  int result = [&]<class T>(T a) { return n + a; }(2);
};
int main() { return X{}.result; }
