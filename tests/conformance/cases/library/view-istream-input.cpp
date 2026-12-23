/* cf-test
purpose = "An input iterator reads integers and stops on a failed extraction."
clauses = ["range.istream.overview", "range.istream.iterator", "range.istream.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <sstream>
int main() {
  std::istringstream s("10 12 20 stop 1");
  auto v = std::views::istream<int>(s);
  using I = decltype(v.begin());
  static_assert(std::input_iterator<I>);
  static_assert(!std::copyable<I>);
  static_assert(!std::ranges::forward_range<decltype(v)>);
  int n = 0;
  for (int x : v)
    n += x;
  return s.fail() ? n : 1;
}
