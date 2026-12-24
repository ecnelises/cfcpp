/* cf-test
purpose = "Adapt cancellation to the configured stop source type"
clauses = ["task.class", "task.state"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <concepts>
#include <execution>
#include <stop_token>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct E {
  using stop_source_type = std::stop_source;
};
task<int, E> f() {
  auto t = co_await read_env(std::get_stop_token);
  static_assert(std::same_as<decltype(t), std::stop_token>);
  co_return t.stop_requested() ? 42 : 0;
}
int main() {
  std::inplace_stop_source ss;
  ss.request_stop();
  auto r = sync_wait(write_env(f(), prop{std::get_stop_token, ss.get_token()}));
  return std::get<0>(*r);
}
