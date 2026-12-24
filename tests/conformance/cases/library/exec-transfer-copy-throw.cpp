/* cf-test
purpose = "Deliver an exception from a failed copy on the target scheduler"
clauses = ["exec.continues.on"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
struct X {
  X() = default;
  X(const X &) { throw 42; }
  X(X &&) = default;
};
struct Throwing {
  using sender_concept = sender_tag;
  template <class> static consteval auto get_completion_signatures() {
    return completion_signatures<set_value_t(const X &)>{};
  }
  template <class R> struct Op {
    using operation_state_concept = operation_state_tag;
    R r;
    void start() noexcept {
      const X x;
      set_value(std::move(r), x);
    }
  };
  template <class R> auto connect(R r) { return Op<R>{std::move(r)}; }
};
int main() {
  try {
    std::this_thread::sync_wait(continues_on(Throwing{}, inline_scheduler{}));
  } catch (int x) {
    return x;
  }
  return 0;
}
