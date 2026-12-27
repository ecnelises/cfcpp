/* cf-test
purpose = "Nested lambda parameters in a predicate do not capture an unrelated outer variable."
clauses = ["expr.prim.lambda", "dcl.contract.func"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 0;
  auto f = [=]() pre([](int n) { return n > 0; }(42)) { return 42; };
  auto g = [=]() pre([]<class T>(T n) noexcept(true) -> T {
    return n > 0;
  }(42) != 0) { return 42; };
  return f() == 42 ? g() : 1;
}
