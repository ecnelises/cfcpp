/* cf-test
purpose = "Convert the mutable sentinel to its const counterpart and keep the underlying iterator categories."
clauses = ["range.take.while.overview", "range.take.while.view", "range.take.while.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct Data : std::ranges::view_interface<Data> {
  int values[3] = {20, 22, 50};
  int *begin() { return values; }
  int *end() { return values + 3; }
  const int *begin() const { return values; }
  const int *end() const { return values + 3; }
};
int main() {
  auto v = std::views::take_while(Data{}, [](int n) { return n < 30; });
  const auto &c = v;
  decltype(c.end()) end = v.end();
  static_assert(std::ranges::contiguous_range<const decltype(v)>);
  static_assert(!std::ranges::common_range<decltype(v)>);
  int sum = 0;
  for (auto i = c.begin(); i != end; ++i) sum += *i;
  return sum;
}
