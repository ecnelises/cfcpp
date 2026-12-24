/* cf-test
purpose = "Prefer an explicit forwarding decision over the base class"
clauses = ["exec.fwd.env"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

struct Tag {
  constexpr bool query(std::forwarding_query_t) const noexcept { return true; }
};
struct Bad : std::forwarding_query_t {
  constexpr bool query(std::forwarding_query_t) const noexcept { return false; }
};
static_assert(std::forwarding_query(Tag{}));
static_assert(!std::forwarding_query(Bad{}));
int main() { return 42; }
