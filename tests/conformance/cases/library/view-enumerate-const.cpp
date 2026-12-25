/* cf-test
purpose = "Converting to a const iterator preserves the position and yields a read-only element."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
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
  auto v = Source{} | std::views::enumerate;
  auto it = v.begin();
  const auto& c = v;
  decltype(c.begin()) i = ++it;
  auto [k, x] = *i;
  static_assert(std::same_as<decltype(x), const P&>);
  return i.index() == 1 && k == 1 ? x.first + std::get<1>(c[0]).first : 0;
}
