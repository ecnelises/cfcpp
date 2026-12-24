/* cf-test
purpose = "Diagnose an exception escaping the predicate in constant evaluation."
clauses = ["basic.contract.eval", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
constexpr bool check(int n) {
  if (!n)
    throw 1;
  return true;
}
constexpr int f(int n) {
  contract_assert(check(n)); // cf-fail
  return n;
}
static_assert(f(0) == 0);
