/* cf-test
purpose = "Apply the queried completion adaptor before connection"
clauses = ["exec.as.awaitable", "exec.get.await.adapt"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "awaitable_task.hpp"
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Policy {
  template <class S> auto operator()(S &&s) const { return just(42); }
};
struct S {
  using sender_concept = sender_tag;
  template <class Self> static consteval auto get_completion_signatures() {
    return completion_signatures<set_value_t(int)>{};
  }
  auto get_env() const noexcept {
    return prop{get_await_completion_adaptor, Policy{}};
  }
};
Task f() { co_return co_await S{}; }
int main() {
  auto t = f();
  return t.result();
}
