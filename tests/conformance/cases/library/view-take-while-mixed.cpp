/* cf-test
purpose = "Compare a mutable sentinel with a const iterator when the base sentinel supports it."
clauses = ["range.take.while.overview", "range.take.while.view", "range.take.while.sentinel"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
struct Data : std::ranges::view_interface<Data> {
  int values[2] = {42, 50};
  int *begin() { return values; }
  int *end() { return values + 2; }
  const int *begin() const { return values; }
  const int *end() const { return values + 2; }
};
int main() {
  auto v = std::views::take_while(Data{}, [](int n) { return n < 43; });
  const auto &c = v;
  auto it = c.begin();
  auto end = v.end();
  return it != end && it + 1 == end ? *it : 0;
}
