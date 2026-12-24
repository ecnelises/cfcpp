/* cf-test
purpose = "Rethrow an exception pointer received from a sender"
clauses = ["exec.as.awaitable"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "awaitable_task.hpp"
#include <exception>
#include <execution>

namespace ex = std::execution;
using namespace ex;
Task f() {
  try {
    co_await just_error(std::make_exception_ptr(42));
  } catch (int n) {
    co_return n;
  }
  co_return 1;
}
int main() {
  auto t = f();
  return t.result();
}
