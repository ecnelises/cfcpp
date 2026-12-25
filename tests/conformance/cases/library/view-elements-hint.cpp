/* cf-test
purpose = "Forward an approximate size without making the projected range sized."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
struct Stop {
  P *p;
  friend bool operator==(P *i, Stop s) { return i == s.p; }
};
struct Source {
  P data[2];
  P *begin() { return data; }
  Stop end() { return {data + 2}; }
  unsigned reserve_hint() const { return 42; }
};
int main() {
  Source r{};
  const auto v = r | std::views::keys;
  static_assert(!std::ranges::sized_range<decltype(v)>);
  return v.reserve_hint();
}
