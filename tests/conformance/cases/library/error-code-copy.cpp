/* cf-test
purpose = "Copy and assign the base description and the stored error code."
clauses = ["syserr.syserr.members"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
int main() {
  auto a = std::make_error_code(std::errc::io_error);
  std::system_error e(a);
  auto f = e;
  std::system_error g(42, std::system_category());
  g = f;
  return g.code() == a && g.code() == f.code() &&
                 std::string(e.what()) == g.what()
             ? 42
             : 1;
}
