/* cf-test
purpose = "An input-only base reruns the prefix search without caching while const iteration stays unavailable."
clauses = ["range.drop.while.view", "range.drop.while.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct Cursor {
  using value_type = int;
  using difference_type = long;
  int *p;
  int &operator*() const { return *p; }
  Cursor &operator++() { ++p; return *this; }
  void operator++(int) { ++*this; }
  bool operator==(const Cursor&) const = default;
};
struct Input : std::ranges::view_interface<Input> {
  int values[2] = {1, 20};
  Cursor begin() { return {values}; }
  Cursor end() { return {values + 2}; }
};
int main() {
  int calls = 0;
  auto v = std::views::drop_while(Input{}, [&](int n) { ++calls; return n < 10; });
  static_assert(!std::ranges::forward_range<Input>);
  static_assert(!std::ranges::range<const decltype(v)>);
  if (*v.begin() != 20 || calls != 2) return 1;
  int n = *v.begin();
  return n + 18 + calls;
}
