/* cf-test
purpose = "Read the value of a local constexpr scoped enum."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  enum class E { A = 42 };
  constexpr E n = E::A;
  struct X {
    int x = [=] { return int(n); }();
  };
  return X{}.x;
}
