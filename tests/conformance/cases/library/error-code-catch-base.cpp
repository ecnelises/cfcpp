/* cf-test
purpose = "A system error is catchable as a runtime error with the same explanation."
clauses = ["syserr.syserr.overview","except.handle"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
#include <stdexcept>
int main() {
  try {
    throw std::system_error(std::make_error_code(std::errc::io_error), "ops");
  } catch (const std::runtime_error &e) {
    return std::string(e.what()).find("ops") == 0 ? 42 : 1;
  }
  return 2;
}
