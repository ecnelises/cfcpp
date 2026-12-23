/* cf-test
purpose = "Use the target C error numbers for overflow, would-block and timeout."
clauses = ["system.error.syn","cerrno.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
#include <cerrno>
int main() {
  auto a = std::make_error_condition(std::errc::value_too_large);
  auto b = std::make_error_condition(std::errc::operation_would_block);
  auto c = std::make_error_code(std::errc::timed_out);
  return a.value() == EOVERFLOW && b.value() == EWOULDBLOCK &&
                 c.value() == ETIMEDOUT
             ? 42
             : 1;
}
