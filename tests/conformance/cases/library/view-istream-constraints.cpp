/* cf-test
purpose = "Only compatible input streams and extractable values satisfy the adaptor."
clauses = ["range.istream.overview", "range.istream.iterator", "range.istream.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <sstream>
struct Missing {};
template <class T, class Stream>
concept Readable = requires(Stream &in) { std::views::istream<T>(in); };
static_assert(!Readable<int, std::ostringstream>);
static_assert(!Readable<int, const std::istringstream>);
static_assert(!Readable<Missing, std::istream>);
static_assert(Readable<int, std::istream>);
static_assert(Readable<std::string, std::istringstream>);
int main() {
  std::istringstream in("");
  auto v = std::views::istream<int>(in);
  return v.begin() == v.end() ? 42 : 1;
}
