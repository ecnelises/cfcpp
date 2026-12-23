/* cf-test
purpose = "Enum assignment returns the destination and clear restores the generic category."
clauses = ["syserr.errcondition.modifiers","syserr.errcondition.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
int main() {
  std::error_condition c(7, std::system_category());
  std::error_condition *ptr = &(c = std::errc::permission_denied);
  if (ptr != &c || !c || c.category() != std::generic_category())
    return 1;
  c.assign(2, std::system_category());
  c.clear();
  return !c && c.category() == std::generic_category() ? 42 : 2;
}
