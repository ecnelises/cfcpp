/* cf-test
purpose = "Use the first member as the tag regardless of its spelling"
clauses = ["exec.snd.expos", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
template <class T>
concept Tagged = requires { typename ex::tag_of_t<T>; };
struct Tag {};
struct S {
  using sender_concept = sender_tag;
  Tag first;
  int value;
};
static_assert(Tagged<S> && std::same_as<tag_of_t<S>, Tag>);
int main() { return 42; }
