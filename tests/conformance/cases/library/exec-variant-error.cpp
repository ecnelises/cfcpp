/* cf-test
purpose = "Rethrow an error in the waiting thread"
clauses = ["exec.sync.wait.var"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using std::this_thread::sync_wait;
using namespace ex;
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
  try {
    std::this_thread::sync_wait_with_variant(Choice{2});
  } catch (int e) {
    return e;
  }
  return 0;
}
