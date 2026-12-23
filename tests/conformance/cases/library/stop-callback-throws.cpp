/* cf-test
purpose = "A callback exception dispatches to the terminate handler."
clauses = ["stopcallback.cons", "except.terminate"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdlib>
#include <exception>
#include <stop_token>
void stop() { std::_Exit(42); }
int main() {
  std::set_terminate(stop);
  std::stop_source source;
  std::stop_callback c(source.get_token(), [] { throw 1; });
  source.request_stop();
  return 0;
}
