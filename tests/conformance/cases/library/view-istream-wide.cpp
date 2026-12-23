/* cf-test
purpose = "A wide stream view owns one shared value and starting another iteration reads the next element."
clauses = ["range.istream.overview", "range.istream.iterator", "range.istream.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <sstream>
int main() {
  std::wistringstream s(L"10 20 30");
  auto v = std::views::istream<int>(s);
  static_assert(std::is_same_v<decltype(v), std::ranges::wistream_view<int>>);
  auto a = v.begin();
  auto b = v.begin();
  if (&*a != &*b || *a != 20)
    return 1;
  auto c = std::move(b);
  c++;
  return *a == 30 ? 42 : 2;
}
