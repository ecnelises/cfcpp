/* cf-test
purpose = "Observe cancellation requested after association"
clauses = ["exec.associate", "exec.scope.counting"]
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
  auto task = read_env(std::get_stop_token) | then([](auto token) noexcept {
                return token.stop_requested() ? 42 : 0;
              }) |
              associate(s.get_token());
  s.request_stop();
  auto r = sync_wait(std::move(task));
  auto j = sync_wait(s.join());
  return r && j ? std::get<0>(*r) : 0;
}
