/* cf-test
purpose = "A non-simple base can supply a const iterator starting in C++23."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
struct Source : std::ranges::view_interface<Source> {
  P data[2] = {{20, 1}, {22, 2}};
  P *begin() { return data; }
  P *end() { return data + 2; }
  const P *begin() const { return data; }
  const P *end() const { return data + 2; }
};
int main() {
  auto v = Source{} | std::views::keys;
  const auto& c = v;
#if __cplusplus >= 202302L
  decltype(c.begin()) i = v.begin();
  static_assert(std::same_as<decltype(*i), const int&>);
  int n = *i;
  return n + *++i;
#else
  return std::ranges::range<decltype(c)> ? 42 : 20;
#endif
}
