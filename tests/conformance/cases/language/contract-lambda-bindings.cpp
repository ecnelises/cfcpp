/* cf-test
purpose = "Keep block locals, requirement parameters and init-captures in their own scopes when checking nested assertions."
clauses = ["expr.prim.lambda", "expr.prim.lambda.capture", "dcl.contract.func", "stmt.contract.assert"]
mode = "run"
result = 42
years = [26]
*/
struct Box { int value; };
int main() {
  int n = 0;
  int T = 0;
  auto f = [=]() pre([n = 21] { return n > 0; }())
                 pre([] { int n = 2; return n > 0; }())
                 pre([] { Box n{42}; return n.value > 0; }())
                 pre([]<class T>(T x) { return x > 0; }(42))
                 pre([]<int n>() { return n > 0; }.operator()<42>())
                 pre(requires(int n) { n + 1; }) {
    return [](const int n) pre(n > 0) post(r : r == n) {
      contract_assert(n == 42);
      return n;
    }(42);
  };
  int x = 21;
  auto g = [=]() pre(x > 0) {
    return [x = x * 2] { return x; }();
  };
  return f() == 42 ? g() : 1;
}
