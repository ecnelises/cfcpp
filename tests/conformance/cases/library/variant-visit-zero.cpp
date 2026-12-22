/* cf-test
purpose = "A visitor of no variants is invoked with no arguments"
clauses = ["variant.visit"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  return std::visit([] { return 42; });
}
