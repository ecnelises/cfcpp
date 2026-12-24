/* cf-test
purpose = "Dispatch a tag transformation through a differently named field"
clauses = ["exec.snd.expos", "exec.snd.transform", "exec.domain.default"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Result {
  using sender_concept = sender_tag;
  int n;
};
struct Select {
  template <class T>
  static constexpr Result transform_sender(set_value_t, T s,
                                           const auto &) noexcept {
    return {s.value + 2};
  }
};
struct S {
  using sender_concept = sender_tag;
  Select method;
  int value;
};
static_assert(transform_sender(S{{}, 40}, env<>{}).n == 42);
int main() { return 42; }
