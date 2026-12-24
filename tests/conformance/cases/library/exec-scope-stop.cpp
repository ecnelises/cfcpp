/* cf-test
purpose = "Observe a scope request through a wrapped sender"
clauses = ["exec.scope.counting", "exec.stop.when"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  counting_scope s;
  auto t = s.get_token();
  s.request_stop();
  auto v =
      t.wrap(read_env(std::get_stop_token)) |
      then([](auto token) noexcept { return token.stop_requested() ? 42 : 0; });
  return std::get<0>(*sync_wait(std::move(v)));
}
