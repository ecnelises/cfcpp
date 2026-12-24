/* cf-test
purpose = "Request cancellation of a sibling after failure"
clauses = ["exec.when.all", "exec.get.stop.token"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
struct R {
  using receiver_concept = receiver_tag;
  int *p;
  constexpr void set_value() && noexcept { *p = 42; }
  constexpr void set_value(int x) && noexcept { *p = x; }
  constexpr void set_value(int a, int b) && noexcept { *p = a + b; }
  constexpr void set_error(int x) && noexcept { *p = x; }
  constexpr void set_stopped() && noexcept { *p = 42; }
};
int main() {
  int n = 0;
  int stopped = 0;
  auto s = read_env(std::get_stop_token) | then([&](auto tok) noexcept {
             if (tok.stop_requested())
               stopped = 1;
           });
  auto op = connect(when_all(just_error(42), std::move(s)), R{&n});
  start(op);
  return stopped ? n : 0;
}
