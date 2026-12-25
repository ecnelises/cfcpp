/* cf-test
purpose = "N4861 permits a disengaged predicate box while the later drafts constrain the default constructor."
clauses = ["range.take.while.overview", "range.drop.while.overview", "range.take.while.view", "range.drop.while.view"]
mode = "run"
result = 23
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
struct P {
  P() = delete;
  P(int) {}
  bool operator()(int x) const { return x < 10; }
};
using Base = std::ranges::empty_view<int>;
using A = std::ranges::take_while_view<Base, P>;
using B = std::ranges::drop_while_view<Base, P>;
int main() {
  return (std::default_initializable<A> ? 10 : 11) + (std::default_initializable<B> ? 10 : 12);
}
