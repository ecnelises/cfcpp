/* cf-test
purpose = "Evaluate the same contract assertions at translation and execution time."
clauses = ["dcl.contract.func", "stmt.contract.assert", "basic.contract.eval", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
constexpr int add(const int x) pre(x > 0) post(n : n > x) {
  contract_assert(x != 66);
  return x + 1;
}
static_assert(add(3) == 4);
int main() { return add(41); }
