/* cf-test
purpose = "An implicit handler is active when termination begins due to an escaping exception."
clauses = ["except.terminate","uncaught.exceptions"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
void stop() { std::_Exit(std::uncaught_exceptions() == 0 ? 42 : 2); }
void fail() { throw 7; }
void violation() noexcept { fail(); }
int main() {
  std::set_terminate(stop);
  violation();
  return 0;
}
