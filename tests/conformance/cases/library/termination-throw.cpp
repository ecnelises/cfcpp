/* cf-test
purpose = "An exception escaping an atexit handler invokes the installed terminate handler."
clauses = ["support.start.term", "except.terminate"]
mode = "run"
hosted = true
result = 42
*/
#include <cstdlib>
#include <exception>

void stop() { std::_Exit(42); }
void callback() { throw 1; }
int main() {
  std::set_terminate(stop);
  return std::atexit(callback) ? 1 : 2;
}
