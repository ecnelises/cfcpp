/* cf-test
purpose = "Add a query to the child receiver environment"
clauses = ["exec.write.env"]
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
struct Q : std::forwarding_query_t {
  template <class E>
    requires requires(const E &e, Q q) { e.query(q); }
  constexpr int operator()(const E &e) const noexcept {
    return e.query(*this);
  }
};
int main() {
  auto s = write_env(read_env(Q{}), prop{Q{}, 42});
  int n = 0;
  auto op = connect(std::move(s), R{&n});
  start(op);
  return n;
}
