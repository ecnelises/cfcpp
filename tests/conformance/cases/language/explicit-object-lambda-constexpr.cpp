/* cf-test
purpose = "Read a copied capture across recursive constexpr invocations"
clauses = ["dcl.fct","expr.prim.lambda.capture","expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
int main() {
  constexpr auto f = [k = 2](this auto &self, int n) -> int {
    return n > 0 ? k + self(n - 1) : 0;
  };
  static_assert(f(21) == 42);
  return f(21);
}
