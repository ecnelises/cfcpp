/* cf-test
purpose = "Preserve the active segment and its position on conversion to the const iterator."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
struct Source : std::ranges::view_interface<Source> {
  int data[2] = {20, 22};
  int *begin() { return data; }
  int *end() { return data + 2; }
  const int *begin() const { return data; }
  const int *end() const { return data + 2; }
};
int main() {
  auto v = std::views::concat(Source{}, Source{});
  auto i = v.begin() + 3;
  const auto& c = v;
  decltype(c.begin()) j = i;
  static_assert(std::same_as<decltype(*j), const int&>);
  return j - c.begin() == 3 ? *j + c.front() : 0;
}
