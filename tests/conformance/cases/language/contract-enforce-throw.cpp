/* cf-test
purpose = "Allow a replacement violation handler to throw from an enforced precondition."
clauses = ["basic.contract.eval", "basic.contract.handler", "support.contract.violation"]
mode = "run"
result = 42
years = [26]
*/
#include <contracts>
int seen;
void handle_contract_violation(const std::contracts::contract_violation &v) {
  seen += int(v.kind());
  if (v.is_terminating())
    throw 41;
}
int f() pre(false) { return 7; }
int main() {
  try {
    return f();
  } catch (int n) {
    return n + seen;
  }
}
