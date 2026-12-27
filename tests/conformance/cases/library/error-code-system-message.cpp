/* cf-test
purpose = "A system error code obtains its description through the system category."
clauses = ["syserr.errcat.virtuals", "syserr.errcode.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <string>
#include <system_error>
int main() {
#ifdef _WIN32
  constexpr int code = 5;
#else
  constexpr int code = EACCES;
#endif
  std::error_code e(code, std::system_category());
  auto text = e.message();
  return !text.empty() && text == e.category().message(e.value()) ? 42 : 1;
}
