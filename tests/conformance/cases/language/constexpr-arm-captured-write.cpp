/* cf-test
purpose = "Keep the effects of an invoked lambda in the discarded statement."
clauses = ["stmt.if", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  if constexpr (false) {
    auto f = [&] { ++n; };
    f();
  }
  return n;
}
