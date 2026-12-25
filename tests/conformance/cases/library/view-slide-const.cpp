/* cf-test
purpose = "A mutable random access iterator converts to the const window iterator with its width intact."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_slide = 202202 }
*/
#include <ranges>
struct Source : std::ranges::view_interface<Source> {
  int data[3] = {20, 22, 1};
  int *begin() { return data; }
  int *end() { return data + 3; }
  const int *begin() const { return data; }
  const int *end() const { return data + 3; }
};
int main() {
  auto v = Source{} | std::views::slide(2);
  const auto &c = v;
  decltype(c.begin()) i = v.begin();
  static_assert(std::same_as<decltype((*i)[0]), const int &>);
  return (*i)[0] + (*i)[1];
}
