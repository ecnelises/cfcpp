/* cf-test
purpose = "Expose the joining thread feature macro through version, stop_token and thread."
clauses = ["thread.stoptoken.syn", "thread.jthread.class", "version.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <version>
static_assert(__cpp_lib_jthread == 201911L);
#include <stop_token>
#include <thread>
int main() {
  std::jthread t;
  return !t.request_stop() ? 42 : 1;
}
