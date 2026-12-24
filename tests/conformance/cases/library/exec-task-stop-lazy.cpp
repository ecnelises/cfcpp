/* cf-test
purpose = "Defer the stop bridge until the task queries a stop token"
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
task<int> f() { co_return 42; }
int main() {
  int n = 0;
  std::stop_source s;
  auto r = sync_wait(write_env(f(), StopEnv{s.get_token(), &n}));
  return n == 0 ? std::get<0>(*r) : 1;
}
