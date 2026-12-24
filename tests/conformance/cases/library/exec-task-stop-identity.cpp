/* cf-test
purpose = "Expose an in-place stop token returned by value"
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
struct Original {
  std::inplace_stop_token t;
  auto query(std::get_stop_token_t) const noexcept { return t; }
};
task<int> f(std::inplace_stop_token t) {
  auto x = co_await read_env(std::get_stop_token);
  co_return t == x ? 42 : 0;
}
int main() {
  std::inplace_stop_source ss;
  auto r = sync_wait(write_env(f(ss.get_token()), Original{ss.get_token()}));
  return std::get<0>(*r);
}
