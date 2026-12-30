/* cf-test
purpose = "Read a constexpr double as a value."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  constexpr double n = 42.;
  struct X {
    int x = [=] { return int(n); }();
  };
  return X{}.x;
}
