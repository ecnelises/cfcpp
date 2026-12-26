/* cf-test
purpose = "An exception escaping an at_quick_exit handler invokes the installed terminate handler."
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
  if (std::at_quick_exit(callback))
    return 1;
  std::quick_exit(2);
}
