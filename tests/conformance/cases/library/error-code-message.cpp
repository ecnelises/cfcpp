/* cf-test
purpose = "Delegate messages to the associated error category."
clauses = ["syserr.errcode.observers","syserr.errcondition.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
int main() {
  std::error_code a = std::make_error_code(std::errc::permission_denied);
  auto c = a.default_error_condition();
  return !a.message().empty() && a.message() == c.message() &&
                 a.message() == a.category().message(a.value())
             ? 42
             : 1;
}
