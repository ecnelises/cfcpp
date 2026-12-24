/* cf-test
purpose = "A non-contract mention later in the body permits implicit capture for an assertion."
clauses = ["expr.prim.lambda", "stmt.contract.assert"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 42;
  auto f = [=]() {
    contract_assert(n > 0);
    return n;
  };
  return f();
}
