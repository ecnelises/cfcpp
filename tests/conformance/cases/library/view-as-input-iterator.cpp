/* cf-test
purpose = "Provide a movable input iterator with void postfix increment."
clauses = ["range.as.input.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {20, 22};
  auto v = a | std::views::as_input;
  auto i = v.begin();
  using I = decltype(i);
  static_assert(std::is_move_constructible_v<I> &&
                !std::is_copy_constructible_v<I>);
  static_assert(std::is_move_assignable_v<I> && !std::is_copy_assignable_v<I>);
  static_assert(std::is_same_v<decltype(i++), void>);
  static_assert(
      std::is_same_v<typename I::iterator_concept, std::input_iterator_tag>);
  int n = *i;
  i++;
  return n + *i;
}
