/* cf-test
purpose = "Delegate a system error description to a custom category."
clauses = ["syserr.syserr.members","syserr.errcat.derived"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
struct Cat : std::error_category {
  const char *name() const noexcept override { return "demo"; }
  std::string message(int) const override { return "custom failure"; }
};
int main() {
  Cat c;
  std::system_error e(42, c, "open");
  std::string s = e.what();
  return s.find("open") == 0 && s.find("custom failure") != std::string::npos &&
                 e.code().category() == c
             ? 42
             : 1;
}
