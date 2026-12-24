/* cf-test
purpose = "Delegate a missing domain customization to the algorithm tag"
clauses = ["exec.snd.apply", "exec.domain.default"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct S {
  using sender_concept = sender_tag;
  int x;
};
struct Op {
  static constexpr int apply_sender(S s, int x) noexcept { return x + s.x; }
};
struct Dom {};
static_assert(apply_sender(Dom{}, Op{}, S{40}, 2) == 42);
int main() { return 42; }
