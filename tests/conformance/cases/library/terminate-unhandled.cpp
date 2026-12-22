/* cf-test
purpose = "The active exception is available to a termination handler if no handler matched the original throw."
clauses = ["except.terminate","propagation"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
void stop() {
  if (std::current_exception())
    std::_Exit(42);
  std::_Exit(2);
}
int main() {
  std::set_terminate(stop);
  throw 1;
}
