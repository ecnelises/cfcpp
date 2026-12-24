/* cf-test
purpose = "Consume a future with multiple value signatures"
clauses = ["exec.spawn.future", "exec.sync.wait.var"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;

struct Choice {
  using sender_concept = sender_tag;
  int which;
  template <class> static consteval auto get_completion_signatures() {
    return completion_signatures<set_value_t(int), set_value_t(int, long),
                                 set_error_t(int), set_stopped_t()>{};
  }
  template <class R> struct Op {
    using operation_state_concept = operation_state_tag;
    R r;
    int which;
    void start() noexcept {
      if (which == 0)
        set_value(std::move(r), 42);
      else if (which == 1)
        set_value(std::move(r), 40, 2L);
      else if (which == 2)
        set_error(std::move(r), 42);
      else
        set_stopped(std::move(r));
    }
  };
  template <class R> auto connect(R r) { return Op<R>{std::move(r), which}; }
};
int main() {
  simple_counting_scope s;
  auto f = spawn_future(Choice{1}, s.get_token());
  auto r = std::this_thread::sync_wait_with_variant(std::move(f));
  auto [a, b] = std::get<1>(*r);
  sync_wait(s.join());
  return a + b;
}
