/* cf-test
purpose = "A replacement can have a non-throwing exception specification."
clauses = ["basic.contract.handler", "support.contract.violation"]
mode = "run"
result = 42
years = [26]
*/
#include <contracts>
void handle_contract_violation(
    const std::contracts::contract_violation &) noexcept {}
int main() {
  contract_assert(true);
  return 42;
}
