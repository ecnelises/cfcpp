/* cf-test
purpose = "Catch a violation handler exception inside the block containing an assertion statement."
clauses = ["basic.contract.eval", "stmt.contract.assert", "except.handle"]
mode = "run"
result = 42
years = [26]
*/
#include <contracts>
void handle_contract_violation(const std::contracts::contract_violation &v) {
  throw int(v.kind());
}
int main() {
  try {
    contract_assert(false);
  } catch (int n) {
    return n + 39;
  }
  return 0;
}
