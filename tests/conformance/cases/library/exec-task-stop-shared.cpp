/* cf-test
purpose = "Bridge a requested shared stop token"
clauses = ["task.state"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <stop_token>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
task<int> f() {
  auto x = co_await read_env(std::get_stop_token);
  co_return x.stop_requested() ? 42 : 1;
}
int main() {
  std::stop_source ss;
  ss.request_stop();
  auto r = sync_wait(write_env(f(), prop{std::get_stop_token, ss.get_token()}));
  return r ? std::get<0>(*r) : 2;
}
