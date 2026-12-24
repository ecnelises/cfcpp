/* cf-test
purpose = "Preserve the original sender reference in an identity transform"
clauses = ["exec.snd.transform"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct S {
  using sender_concept = sender_tag;
  int x;
};
static_assert(std::same_as<decltype(transform_sender(S{42}, env<>{})), S>);
static_assert(noexcept(transform_sender(S{}, env<>{})));
int main() {
  S s{42};
  auto &r = transform_sender(s, env<>{});
  return &r == &s ? r.x : 0;
}
