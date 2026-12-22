/* cf-test
purpose = "An integer sequence argument deduces a nonempty value pack through the index_sequence alias"
clauses = ["temp.alias","temp.deduct.type"]
mode = "run"
result = 42
*/
#include <utility>
template <class T> struct Fixed {
  using type = T;
  T data;
  constexpr Fixed(T v) noexcept : data(v) {}
};
template <std::size_t... I> constexpr int count(std::index_sequence<I...>) {
  return sizeof...(I);
}
int main() { return 40 + count(std::make_index_sequence<2>{}); }
