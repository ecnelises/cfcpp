/* cf-test
purpose = "The final successful extraction is visible even when it sets eofbit."
clauses = ["range.istream.overview", "range.istream.iterator", "range.istream.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <sstream>
int main() {
  std::istringstream s("1 2");
  auto r = std::views::istream<int>(s);
  if (s.peek() != '1')
    return 1;
  auto it = r.begin();
  if (it == std::default_sentinel || *it != 1)
    return 2;
  ++it;
  if (!s.eof() || it == std::default_sentinel || *it != 2)
    return 3;
  ++it;
  return std::default_sentinel == it ? 42 : 4;
}
