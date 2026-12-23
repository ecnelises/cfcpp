/* cf-test
purpose = "The target ABI maps EINVAL in the system category to the generic condition."
clauses = ["syserr.errcat.objects","syserr.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
#include <cerrno>
int main() {
  std::error_code a(EINVAL, std::system_category());
  return a.default_error_condition() == std::errc::invalid_argument &&
                 a == std::errc::invalid_argument &&
                 a.category() != std::generic_category()
             ? 42
             : 1;
}
