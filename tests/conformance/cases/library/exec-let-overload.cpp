/* cf-test
purpose = "Select an inner operation from multiple value signatures"
clauses = ["exec.let"]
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
struct F {
  auto operator()(int &x) && { return just(x); }
  auto operator()(int &x, long &y) && { return just(int(x + y)); }
};
int main() {
  auto r = sync_wait(Choice{1} | let_value(F{}));
  return std::get<0>(*r);
}
