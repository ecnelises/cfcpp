/* cf-test
purpose = "Use a domain customization before the algorithm tag"
clauses = ["exec.snd.apply"]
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
struct A {};
struct Dom {
  constexpr int apply_sender(A, S s, int x) const noexcept { return x + s.x; }
};
static_assert(apply_sender(Dom{}, A{}, S{40}, 2) == 42);
int main() { return 42; }
