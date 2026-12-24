/* cf-test
purpose = "Convert cancellation to a disengaged optional"
clauses = ["exec.stopped.opt"]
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
  auto s = Maybe{true} | stopped_as_optional;
  static_assert(!sends_stopped<decltype(s)>);
  auto r = sync_wait(std::move(s));
  return r && !std::get<0>(*r) ? 42 : 0;
}
