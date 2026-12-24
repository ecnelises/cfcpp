/* cf-test
purpose = "Select a member template accessor for a sender"
clauses = ["exec.snd.expos"]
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
  template <std::size_t I> auto get() {
    if constexpr (I == 0)
      return Tag{};
    else
      return x;
  }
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

static_assert(std::same_as<tag_of_t<S>, Tag>);
int main() { return 42; }
