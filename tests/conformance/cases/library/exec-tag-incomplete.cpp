/* cf-test
purpose = "Disable the tag query for a missing tuple accessor"
clauses = ["exec.snd.expos"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>
#include <type_traits>

namespace ex = std::execution;
using namespace ex;
template <class T>
concept Tagged = requires { typename ex::tag_of_t<T>; };
struct Tag {};
struct S {
  using sender_concept = sender_tag;
  Tag tag;
  int n;
};
namespace std {
template <> struct tuple_size<S> : integral_constant<size_t, 2> {};
} // namespace std
static_assert(!Tagged<S>);
int main() { return 42; }
