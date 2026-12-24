/* cf-test
purpose = "Preserve distinct tuple alternatives and other completions"
clauses = ["exec.into.variant", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <tuple>
#include <utility>
#include <variant>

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
using S = decltype(Choice{} | into_variant);
using V = std::variant<std::tuple<int>, std::tuple<int, long>>;
static_assert(
    std::same_as<completion_signatures_of_t<S>,
                 completion_signatures<set_value_t(V), set_error_t(int),
                                       set_stopped_t()>>);
static_assert(!std::invocable<decltype(sync_wait), Choice>);
int main() { return 42; }
