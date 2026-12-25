/* cf-test
purpose = "Only the original C++20 split accepts a single-pass range."
clauses = ["range.split.overview", "range.split.view"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
#include <sstream>
template<class R> concept Split = requires(R& r) { std::views::split(r, 0); };
int main() {
  std::istringstream input("1 2");
  auto r = std::views::istream<int>(input);
  return Split<decltype(r)> ? 20 : 42;
}
