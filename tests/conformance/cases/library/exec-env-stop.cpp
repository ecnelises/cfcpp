/* cf-test
purpose = "Observe cancellation through an environment property"
clauses = ["exec.get.stop.token"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <stop_token>
#include <type_traits>

namespace ex = std::execution;
int main() {
  std::inplace_stop_source s;
  ex::env e{ex::prop{std::get_stop_token, s.get_token()}};
  static_assert(std::is_same_v<std::stop_token_of_t<decltype(e)>,
                               std::inplace_stop_token>);
  s.request_stop();
  return std::get_stop_token(e).stop_requested() ? 42 : 1;
}
