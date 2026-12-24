/* cf-test
purpose = "Invoke a callback once across two cancellation sources"
clauses = ["exec.scope.counting", "exec.stop.when"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <stop_token>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct F {
  int *n;
  void operator()() && noexcept { ++*n; }
};
int main() {
  counting_scope s;
  std::inplace_stop_source a;
  int n = 0;
  auto sender = s.get_token().wrap(read_env(std::get_stop_token));
  auto collect = then(std::move(sender), [&](auto token) {
    using T = decltype(token);
    static_assert(std::stoppable_token<T>);
    std::stop_callback_for_t<T, F> cb(token, F{&n});
    a.request_stop();
    s.request_stop();
    return token.stop_requested() && n == 1 ? 42 : 0;
  });
  auto v =
      write_env(std::move(collect), prop{std::get_stop_token, a.get_token()});
  return std::get<0>(*sync_wait(std::move(v)));
}
