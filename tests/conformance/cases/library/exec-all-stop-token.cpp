/* cf-test
purpose = "Share one cancellation state between children"
clauses = ["exec.when.all", "exec.get.stop.token"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <stop_token>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
int main() {
  auto s =
      when_all(read_env(std::get_stop_token), read_env(std::get_stop_token)) |
      then([](auto a, auto b) {
        static_assert(std::same_as<decltype(a), std::inplace_stop_token>);
        return a == b && !a.stop_requested() ? 42 : 0;
      });
  return std::get<0>(*std::this_thread::sync_wait(s));
}
