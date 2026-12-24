/* cf-test
purpose = "Report the source, function, kind, semantic, expression and failure cause."
clauses = ["basic.contract.handler", "support.contract.violation", "support.contract.enum"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <contracts>
int seen;
#line 300 "contract-source.cpp"
int f() pre(false) { return 0; }
void handle_contract_violation(const std::contracts::contract_violation &x) {
  auto loc = x.location();
  if (x.kind() == std::contracts::assertion_kind::pre &&
      x.detection_mode() == std::contracts::detection_mode::predicate_false &&
      x.semantic() == std::contracts::evaluation_semantic::enforce &&
      x.is_terminating() && loc.line() == 300 && loc.column() > 0 &&
      loc.function_name()[0] == 'f' && x.comment()[0] == 'f')
    throw 42;
}
int main() {
  try {
    return f();
  } catch (int i) {
    return i;
  }
}
