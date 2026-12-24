/* cf-test
purpose = "Extract a tag from the sole data-bearing base class"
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
struct Base {
  Tag first;
  int n;
};
struct S : Base {
  using sender_concept = sender_tag;
};
static_assert(Tagged<S> && std::same_as<tag_of_t<S>, Tag>);
int main() { return 42; }
