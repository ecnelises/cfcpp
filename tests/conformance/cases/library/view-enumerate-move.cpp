/* cf-test
purpose = "Combine the index with the result of the base iterator's customized iter_move."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
#include <tuple>
struct It {
  using value_type = int;
  using difference_type = long;
  using iterator_concept = std::input_iterator_tag;
  int *p = nullptr;
  int& operator*() const { return *p; }
  It& operator++() { ++p; return *this; }
  void operator++(int) { ++*this; }
  bool operator==(const It&) const = default;
  friend int iter_move(const It& i) noexcept { return *i.p + 20; }
};
int main() {
  int a[]{5, 21};
  auto v = std::ranges::subrange(It{a}, It{a+2}) | std::views::enumerate;
  auto i = v.begin();
  ++i;
  static_assert(noexcept(std::ranges::iter_move(i)));
  auto [index, value] = std::ranges::iter_move(i);
  return index + value;
}
