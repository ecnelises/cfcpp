/* cf-test
purpose = "The explanatory string includes the supplied prefix and a description."
clauses = ["syserr.syserr.members"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
int main() {
  auto a = std::make_error_code(std::errc::invalid_argument);
  std::system_error e(a, "compile");
  std::string s = e.what();
  return e.code() == a && s.find("compile") != std::string::npos &&
                 s.find(a.message()) != std::string::npos
             ? 42
             : 1;
}
