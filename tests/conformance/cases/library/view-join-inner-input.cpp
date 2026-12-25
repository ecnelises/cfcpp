/* cf-test
purpose = "An inner stream's move-only iterator is advanced in place."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <ranges>
#include <sstream>
int main() {
  std::istringstream a("20"), b("22");
  std::ranges::istream_view<int> rows[]{std::views::istream<int>(a), std::views::istream<int>(b)};
  auto v = rows | std::views::join;
  auto i = v.begin();
  static_assert(std::same_as<decltype(i++), void>);
  int n = 0;
  for (; i != v.end(); i++) n += *i;
  return n;
}
