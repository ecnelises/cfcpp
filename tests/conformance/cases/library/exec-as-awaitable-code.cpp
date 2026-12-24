/* cf-test
purpose = "Convert an error code into a system error"
clauses = ["exec.as.awaitable"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "awaitable_task.hpp"
#include <execution>
#include <system_error>

namespace ex = std::execution;
using namespace ex;
Task f() {
  try {
    co_await just_error(std::make_error_code(std::errc::invalid_argument));
  } catch (const std::system_error &e) {
    co_return e.code() == std::errc::invalid_argument ? 42 : 1;
  }
  co_return 2;
}
int main() {
  auto t = f();
  return t.result();
}
