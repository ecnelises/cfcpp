/* cf-test
purpose = "Exclude a tag when auto would require a deleted copy"
clauses = ["exec.snd.expos", "expr.type.conv"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
template <class T>
concept Tagged = requires { typename ex::tag_of_t<T>; };
struct Tag {
  Tag() = default;
  Tag(Tag &&) = default;
  Tag(const Tag &) = delete;
};
struct S {
  using sender_concept = sender_tag;
  Tag tag;
  int n;
};
static_assert(!Tagged<S>);
int main() { return 42; }
