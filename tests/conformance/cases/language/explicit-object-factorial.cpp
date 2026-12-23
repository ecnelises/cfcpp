/* cf-test
purpose = "Recurse through a const closure in constant evaluation"
clauses = ["dcl.fct","expr.prim.lambda.closure","expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
constexpr auto fact = [](this auto &&self, int n) -> int {
  return n < 2 ? 1 : n * self(n - 1);
};
static_assert(fact(5) == 120);
int main() { return fact(4) + 18; }
