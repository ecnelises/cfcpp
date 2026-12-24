/* cf-test
purpose = "Apply a tag transformation before processing the start domain"
clauses = ["exec.snd.transform", "exec.domain.default"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct S {
  using sender_concept = sender_tag;
  int n;
};
struct Tag {
  template <class T>
  static constexpr S transform_sender(set_value_t, T s, const auto &) noexcept {
    return {s.x + 1};
  }
};
struct R {
  using sender_concept = sender_tag;
  Tag tag;
  int x;
};
static_assert(transform_sender(R{{}, 41}, env<>{}).n == 42);
int main() { return 42; }
