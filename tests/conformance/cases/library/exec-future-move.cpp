/* cf-test
purpose = "Move a future sender carrying multiple values"
clauses = ["exec.spawn.future", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <concepts>
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  simple_counting_scope s;
  auto f = spawn_future(just(40, 2), s.get_token());
  using F = decltype(f);
  static_assert(sender<F> && !std::copy_constructible<F> && !sender<F &> &&
                sends_stopped<F>);
  static_assert(std::same_as<tag_of_t<F>, spawn_future_t>);
  auto [x, y] = *sync_wait(std::move(f));
  sync_wait(s.join());
  return x + y;
}
