/* cf-test
purpose = "Determine a tuple sender tag through an associated accessor"
clauses = ["exec.snd.expos", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <cstddef>
#include <execution>
#include <tuple>
#include <type_traits>

namespace ex = std::execution;
using namespace ex;
struct Tag {};
struct S {
  using sender_concept = sender_tag;
  int x;
};
namespace std {
template <> struct tuple_size<S> : integral_constant<size_t, 2> {};
template <> struct tuple_element<0, S> {
  using type = Tag;
};
template <> struct tuple_element<1, S> {
  using type = int;
};
} // namespace std
template <std::size_t I> auto get(S s) {
  if constexpr (I == 0)
    return Tag{};
  else
    return s.x;
}
static_assert(std::same_as<tag_of_t<S>, Tag>);
int main() { return 42; }
