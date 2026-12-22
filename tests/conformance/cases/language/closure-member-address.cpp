/* cf-test
purpose = "A non-static closure call operator has a pointer-to-member address through a type alias"
clauses = ["expr.prim.lambda.closure","expr.unary.op"]
mode = "run"
result = 42
*/
int main() {
  auto f = [](int n) { return n + 1; };
  using F = decltype(f);
  auto p = &F::operator();
  return (f.*p)(41);
}
