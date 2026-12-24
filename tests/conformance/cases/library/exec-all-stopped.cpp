/* cf-test
purpose = "Leave the waiting result disengaged on cancellation"
clauses = ["exec.when.all", "exec.sync.wait"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
struct Maybe {
  using sender_concept = sender_tag;
  bool stop;
  template <class> static consteval auto get_completion_signatures() {
    return completion_signatures<set_value_t(int), set_stopped_t()>{};
  }
  template <class R> struct Op {
    using operation_state_concept = operation_state_tag;
    bool stop;
    R r;
    void start() noexcept {
      if (stop)
        set_stopped(std::move(r));
      else
        set_value(std::move(r), 42);
    }
  };
  template <class R> auto connect(R r) { return Op<R>{stop, std::move(r)}; }
};
int main() {
  auto r = std::this_thread::sync_wait(when_all(Maybe{true}, just(3)));
  return !r ? 42 : 1;
}
