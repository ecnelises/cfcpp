/* cf-test
purpose = "Make a predicate exception active and available for inspection and rethrow."
clauses = ["basic.contract.eval", "support.contract.enum", "except.handle", "propagation"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <contracts>
#include <exception>
int n;
bool throws() { throw 39; }
void handle_contract_violation(const std::contracts::contract_violation &v) {
  if (v.detection_mode() ==
          std::contracts::detection_mode::evaluation_exception &&
      std::current_exception() && std::uncaught_exceptions() == 0) {
    n = int(v.kind());
    throw;
  }
}
int main() {
  try {
    contract_assert(throws());
  } catch (int e) {
    return e + n;
  }
  return 0;
}
