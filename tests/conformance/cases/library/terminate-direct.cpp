/* cf-test
purpose = "An explicit call to terminate invokes the installed handler."
clauses = ["terminate","support.start.term"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <cstdlib>
void stop() { std::_Exit(42); }
int main() {
  std::set_terminate(stop);
  std::terminate();
}
