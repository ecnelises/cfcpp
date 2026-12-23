/* cf-test
purpose = "Independently copied equal error values have the same hash."
clauses = ["syserr.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
#include <functional>
int main() {
  auto a = std::make_error_code(std::errc::invalid_argument);
  auto b = a;
  std::error_condition c = std::errc::io_error;
  std::error_condition d = c;
  return std::hash<std::error_code>{}(a) == std::hash<std::error_code>{}(b) &&
                 std::hash<std::error_condition>{}(c) ==
                     std::hash<std::error_condition>{}(d)
             ? 42
             : 1;
}
