/* cf-test
purpose = "Rethrow an exception while storing an awaited value"
clauses = ["exec.as.awaitable"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "awaitable_task.hpp"
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
struct X {
  X() = default;
  X(const X &) { throw 42; }
  X(X &&) = default;
};
struct Source {
  using sender_concept = sender_tag;
  template <class Self> static consteval auto get_completion_signatures() {
    return completion_signatures<set_value_t(const X &)>{};
  }
  template <class R> struct State {
    using operation_state_concept = operation_state_tag;
    R receiver;
    void start() noexcept {
      const X x;
      set_value(std::move(receiver), x);
    }
  };
  template <class R> auto connect(R r) const { return State<R>{std::move(r)}; }
};
Task f() {
  try {
    co_await Source{};
  } catch (int n) {
    co_return n;
  }
  co_return 1;
}
int main() {
  auto t = f();
  return t.result();
}
