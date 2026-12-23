/* cf-test
purpose = "Map portable error factories to the corresponding target errno value."
clauses = ["syserr.errcode.nonmembers","syserr.errcondition.nonmembers","system.error.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
#include <cerrno>
int main() {
  std::error_condition a = std::errc::file_exists;
  auto e = std::make_error_code(std::errc::file_exists);
  return e.value() == EEXIST && e.category() == std::generic_category() &&
                 e == a && a == std::errc::file_exists
             ? 42
             : 1;
}
