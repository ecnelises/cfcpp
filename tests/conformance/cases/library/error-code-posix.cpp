/* cf-test
purpose = "The native invalid-parameter code maps to the generic invalid_argument condition."
clauses = ["syserr.errcat.objects","syserr.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
#include <cerrno>
int main() {
#ifdef _WIN32
  constexpr int invalid = 87; // ERROR_INVALID_PARAMETER
#else
  constexpr int invalid = EINVAL;
#endif
  std::error_code a(invalid, std::system_category());
  return a.default_error_condition() == std::errc::invalid_argument &&
                 a == std::errc::invalid_argument &&
                 a.category() != std::generic_category()
             ? 42
             : 1;
}
