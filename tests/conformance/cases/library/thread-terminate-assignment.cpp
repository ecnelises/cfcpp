/* cf-test
purpose = "Overwriting a joinable thread calls the installed terminate handler."
clauses = ["thread.thread.assign", "except.terminate"]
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
  std::thread t([] {});
  t = std::thread();
  return 1;
}
