/* cf-test
purpose = "Escaping the initial callable by exception calls the installed terminate handler."
clauses = ["thread.thread.constr", "except.terminate"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>

#include <cstdlib>
#include <exception>
void stop() { std::_Exit(42); }
int main() {
  std::set_terminate(stop);
  std::thread t([] { throw 1; });
  t.join();
  return 1;
}
