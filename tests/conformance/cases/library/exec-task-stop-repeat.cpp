/* cf-test
purpose = "Connect the stop bridge once and forward later cancellation"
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
struct StopEnv {
  std::stop_token token;
  int *calls;
  std::stop_token query(std::get_stop_token_t) const noexcept {
    ++*calls;
    return token;
  }
};
task<int> f(std::stop_source *source) {
  auto a = co_await read_env(std::get_stop_token);
  source->request_stop();
  auto b = co_await read_env(std::get_stop_token);
  co_return a == b &&b.stop_requested() ? 42 : 2;
}
int main() {
  int n = 0;
  std::stop_source s;
  auto r = sync_wait(write_env(f(&s), StopEnv{s.get_token(), &n}));
  return n == 1 ? std::get<0>(*r) : n;
}
