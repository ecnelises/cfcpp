/* cf-test
purpose = "Import the handler interface through the standard library module."
clauses = ["contracts.syn", "std.modules", "basic.contract.handler"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
import std;
int n;
void handle_contract_violation(const std::contracts::contract_violation &v) {
  throw int(v.kind());
}
int main() {
  try {
    contract_assert(false);
  } catch (int i) {
    return i + 39;
  }
  return 0;
}
