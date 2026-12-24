/* cf-test
purpose = "Derive signatures from the augmented environment"
clauses = ["exec.write.env", "exec.getcomplsigs"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Q : std::forwarding_query_t {
  template <class E>
    requires requires(const E &e, Q q) { e.query(q); }
  constexpr int operator()(const E &e) const noexcept {
    return e.query(*this);
  }
};
using S = decltype(write_env(read_env(Q{}), prop{Q{}, 42}));
static_assert(sender_in<S, env<>>);
static_assert(std::same_as<completion_signatures_of_t<S, env<>>,
                           completion_signatures<set_value_t(int)>>);
int main() { return 42; }
