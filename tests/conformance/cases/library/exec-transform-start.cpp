/* cf-test
purpose = "Select a start transformation from the receiver domain"
clauses = ["exec.snd.transform"]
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
struct Dom {
  static constexpr S transform_sender(start_t, S s, const auto &) noexcept {
    return S{s.x + 1};
  }
};
constexpr auto e = prop{get_domain, Dom{}};
static_assert(transform_sender(S{41}, e).x == 42);
int main() { return 42; }
