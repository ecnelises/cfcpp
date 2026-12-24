/* cf-test
purpose = "Expose the original in-place token to a backend"
clauses = ["exec.parschedrepl.recvproxy"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "parallel_backend.hpp"
#include <execution>
#include <stop_token>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  std::inplace_stop_source stop;
  stop.request_stop();
  auto r = sync_wait(write_env(schedule(get_parallel_scheduler()),
                               prop{std::get_stop_token, stop.get_token()}));
  return !r && Backend::query ? 42 : 0;
}
